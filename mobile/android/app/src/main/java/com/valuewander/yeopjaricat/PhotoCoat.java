package com.valuewander.yeopjaricat;

import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.graphics.PointF;
import android.util.Base64;
import java.io.DataInputStream;
import java.io.IOException;
import java.util.Arrays;
import java.util.zip.GZIPInputStream;

/** Persisted photo appearance shared by the preview and every animated pose. */
final class PhotoCoat {
    static final int ID = 11;
    static final String PREF = "photo_coat_v1";
    private static final int GRID = 24;
    private static final int MATERIAL_SIZE = 64;
    private final int[] samples;
    final CatTraits traits;
    private final int[][] pawPalette=new int[4][];
    private final int[] palette = new int[3 + 2 * MATERIAL_SIZE * MATERIAL_SIZE];

    private PhotoCoat(int[] samples,CatTraits traits) {
        this.samples = samples;
        this.traits=traits;
        palette[1] = samples[0];
        palette[2] = samples[1];
        long red=0,green=0,blue=0;
        for(int i=2;i<samples.length;i++){
            red+=Color.red(samples[i]);green+=Color.green(samples[i]);blue+=Color.blue(samples[i]);
        }
        int count=samples.length-2;
        int base=Color.rgb((int)(red/count),(int)(green/count),(int)(blue/count));
        for (int part = 0; part < 2; part++) {
            for (int y = 0; y < MATERIAL_SIZE; y++) {
                for (int x = 0; x < MATERIAL_SIZE; x++) {
                    float sx = x * (GRID - 1f) / (MATERIAL_SIZE - 1);
                    float sy = y * (GRID - 1f) / (MATERIAL_SIZE - 1);
                    int col = (int)sx, row = (int)sy;
                    int origin = 2 + part * GRID * GRID;
                    int top = origin + row * GRID, bottom = origin + Math.min(GRID-1,row+1)*GRID;
                    int next = Math.min(GRID-1,col+1);
                    int upper = mix(samples[top+col],samples[top+next],sx-col);
                    int lower = mix(samples[bottom+col],samples[bottom+next],sx-col);
                    // Feather the photographed patches into one underlying coat.
                    // At UV boundaries a stretched last texel would form a stripe.
                    float edge=Math.min(Math.min(x,63-x),Math.min(y,63-y))/10f;
                    palette[3 + part*4096 + y*64 + x] = mix(base,mix(upper,lower,sy-row),
                            Math.min(1,edge)*(part==0?.87f:.72f));
                }
            }
        }
        pawPalette[0]=palette;
        if(traits!=null && traits.pawSeen)for(int level=1;level<4;level++){
            pawPalette[level]=new int[palette.length];
            for(int id=3;id<palette.length;id++)pawPalette[level][id]=mix(palette[id],traits.pawColor,level*.29f);
        }
    }

    private static int mix(int a, int b, float f) {
        return Color.rgb(Math.round(Color.red(a)*(1-f)+Color.red(b)*f),
                Math.round(Color.green(a)*(1-f)+Color.green(b)*f),
                Math.round(Color.blue(a)*(1-f)+Color.blue(b)*f));
    }

    static PhotoCoat sample(Bitmap photo, PointF left, PointF right, PointF flank) {
        return sample(photo,left,right,flank,null);
    }
    static PhotoCoat sample(Bitmap photo, PointF left, PointF right, PointF flank,CatPhotoAnalysis analysis) {
        float dx=right.x-left.x, dy=right.y-left.y;
        float gap=(float)Math.hypot(dx,dy);
        if (dx < 6 || gap < 9 || Math.abs(dy)>dx)
            throw new IllegalArgumentException("사진 왼쪽 눈, 오른쪽 눈 순서로 정면에 가까운 사진에서 골라 주세요.");
        float cx=(left.x+right.x)/2, cy=(left.y+right.y)/2;
        int radius=Math.max(1,Math.min(8, Math.round(gap*.028f)));
        int[] result = new int[2+2*GRID*GRID];
        result[0]=sampleColor(photo,left.x,left.y,Math.max(1,radius/2));
        result[1]=sampleColor(photo,right.x,right.y,Math.max(1,radius/2));
        for (int y=0; y<GRID; y++) {
            for (int x=0; x<GRID; x++) {
                float u=x/(GRID-1f)-.5f,v=y/(GRID-1f)-.5f;
                float fx=u*1.66f, fy=v*1.58f-.16f;
                // Sample hair around the eyes and muzzle; the rig supplies lids, nose and whiskers.
                if (Math.abs(Math.abs(fx)-.5f)<.27f && Math.abs(fy)<.24f)
                    fy=fy<0?-.25f:.26f;
                if (Math.abs(fx)<.25f && fy>.17f) fx=Math.copySign(.28f,fx);
                result[2+y*GRID+x]=furColor(photo,analysis,cx+dx*fx-dy*fy,cy+dy*fx+dx*fy,cx,cy,radius);
                result[2+GRID*GRID+y*GRID+x]=furColor(photo,analysis,flank.x+dx*u*.94f-dy*v*.94f,
                        flank.y+dy*u*.94f+dx*v*.94f,flank.x,flank.y,radius);
            }
        }
        return new PhotoCoat(result,analysis==null?null:analysis.measure(left,right,flank));
    }
    private static int furColor(Bitmap photo,CatPhotoAnalysis analysis,float x,float y,float cx,float cy,int radius){
        if(analysis!=null && analysis.inside(cx,cy)){
            for(int i=0;i<10 && !analysis.inside(x,y);i++){x+=(cx-x)*.25f;y+=(cy-y)*.25f;}
        }
        return sampleColor(photo,x,y,radius);
    }

    private static int sampleColor(Bitmap photo,float px,float py,int radius) {
        int x=Math.round(px),y=Math.round(py);
        int[] reds=new int[9],greens=new int[9],blues=new int[9];
        int count=0;
        for (int j=-1;j<=1;j++) for (int i=-1;i<=1;i++) {
            int p=photo.getPixel(Math.min(photo.getWidth()-1,Math.max(0,x+i*radius)),
                    Math.min(photo.getHeight()-1,Math.max(0,y+j*radius)));
            if (Color.alpha(p)<100) continue;
            reds[count]=Color.red(p); greens[count]=Color.green(p); blues[count++]=Color.blue(p);
        }
        if (count==0) throw new IllegalArgumentException("투명한 부분 대신 털과 눈이 보이는 사진을 골라 주세요.");
        Arrays.sort(reds,0,count);Arrays.sort(greens,0,count);Arrays.sort(blues,0,count);
        return Color.rgb(reds[count/2],greens[count/2],blues[count/2]);
    }

    String encode() {
        byte[] bytes=new byte[samples.length*3];
        int i=0;
        for(int p:samples){bytes[i++]=(byte)Color.red(p);bytes[i++]=(byte)Color.green(p);bytes[i++]=(byte)Color.blue(p);}
        String colors=Base64.encodeToString(bytes,Base64.NO_WRAP);
        return traits==null?colors:"v2."+colors+"."+traits.encode();
    }
    static PhotoCoat decode(String data) {
        if(data==null || data.length()>5000)return null;
        try {
            CatTraits traits=null;
            if(data.startsWith("v2.")){
                String[] fields=data.split("\\.",-1);
                if(fields.length!=3)return null;
                data=fields[1];traits=CatTraits.decode(fields[2]);
            }
            if(data.length()!=((2+2*GRID*GRID)*3+2)/3*4)return null;
            byte[] b=Base64.decode(data,Base64.NO_WRAP);
            int[] samples=new int[2+2*GRID*GRID];
            if(b.length!=samples.length*3)return null;
            for(int i=0;i<samples.length;i++)samples[i]=Color.rgb(b[3*i]&255,b[3*i+1]&255,b[3*i+2]&255);
            return new PhotoCoat(samples,traits);
        } catch (IllegalArgumentException invalid) {return null;}
    }
    void apply(AssetManager assets,String filename,Bitmap page) throws IOException {
        apply(assets,filename,page,new Workspace());
    }
    static final class Workspace {
        byte[] mask=new byte[0];
        int[] row=new int[0];
    }
    // The lighting in each source frame is independent of the chosen coat.
    // These channel tables preserve the same shade and highlight calculation.
    private static final class Lighting {
        static final byte[] fur=new byte[65536],iris=new byte[65536];
        static {
            for(int l=0;l<256;l++){
                int shadow=Math.max(0,Math.min(255,(l-118)*2));
                float shine=Math.max(0,l-192)/220f;
                for(int channel=0;channel<256;channel++){
                    int index=(l<<8)|channel;
                    int shaded=channel*shadow/255;
                    fur[index]=(byte)Math.round(shaded*(1-shine)+255*shine);
                    iris[index]=(byte)(channel*Math.min(255,Math.max(55,l*2+50))/255);
                }
            }
        }
    }
    void apply(AssetManager assets,String filename,Bitmap page,Workspace scratch) throws IOException {
        int w=page.getWidth(),h=page.getHeight(),n=w*h;
        if(scratch.mask.length<3*n)scratch.mask=new byte[3*n];
        byte[] mask=scratch.mask;
        try(DataInputStream in=new DataInputStream(new GZIPInputStream(assets.open("motions/photo-coats/"+filename+".uvz"),32768))){
            in.readFully(mask,0,3*n);
        }
        PhotoRig rig=traits==null?null:new PhotoRig(assets,filename);
        if(rig!=null && traits.pawSeen)rig.markPaws(mask,w,n);
        int strip=w*Math.min(h,48);
        if(scratch.row.length<strip)scratch.row=new int[strip];
        int[] row=scratch.row;
        byte[] fur=Lighting.fur,iris=Lighting.iris;
        for(int y=0;y<h;y+=48){
            int rows=Math.min(h-y,48);
            page.getPixels(row,0,w,0,y,w,rows);
            int start=y*w;
            for(int x=0;x<w*rows;x++){
                int i=start+x,weight=mask[2*n+i]&255;
                if(weight==0)continue;
                int id=((mask[i]&63)<<8)|(mask[n+i]&255);
                if(id==0)continue;
                int pixel=row[x],p=pawPalette[(mask[i]&255)>>>6][id];
                int sr=(pixel>>16)&255,sg=(pixel>>8)&255,sb=pixel&255;
                int light=(sr*54+sg*183+sb*19)&0xff00;
                byte[] table=id<=2?iris:fur;
                int r=table[light|((p>>16)&255)]&255;
                int g=table[light|((p>>8)&255)]&255;
                int b=table[light|(p&255)]&255;
                if(weight!=255){
                    int keep=255-weight;
                    r=(sr*keep+r*weight+127)/255;
                    g=(sg*keep+g*weight+127)/255;
                    b=(sb*keep+b*weight+127)/255;
                }
                row[x]=(pixel&0xff000000)|(r<<16)|(g<<8)|b;
            }
            page.setPixels(row,0,w,0,y,w,rows);
        }
        if(rig!=null)rig.warp(page,traits);
    }
}

