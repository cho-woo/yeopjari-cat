package com.valuewander.yeopjaricat;

import android.content.res.AssetFileDescriptor;
import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PointF;
import android.graphics.RectF;
import org.tensorflow.lite.Interpreter;
import java.io.FileInputStream;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.FloatBuffer;
import java.nio.channels.FileChannel;
import java.util.Arrays;

/** Runs once in the editor. The live wallpaper only receives compact measurements. */
final class CatPhotoAnalysis {
    private static final int SIDE=257,CAT=8;
    private final boolean[] mask=new boolean[SIDE*SIDE];
    private final float scale,padX,padY;
    private final Bitmap photo;
    RectF face;
    boolean hasCat;
    private boolean portraitSearch;
    PointF[] suggestions;
    private CatPhotoAnalysis(Bitmap photo){
        this.photo=photo;scale=(float)SIDE/Math.max(photo.getWidth(),photo.getHeight());
        padX=(SIDE-photo.getWidth()*scale)/2;padY=(SIDE-photo.getHeight()*scale)/2;
    }
    static CatPhotoAnalysis inspect(AssetManager assets,Bitmap photo)throws Exception{
        CatPhotoAnalysis a=new CatPhotoAnalysis(photo);
        Bitmap thumb=Bitmap.createBitmap(SIDE,SIDE,Bitmap.Config.ARGB_8888);
        Canvas c=new Canvas(thumb);c.drawColor(Color.GRAY);
        c.drawBitmap(photo,null,new RectF(a.padX,a.padY,SIDE-a.padX,SIDE-a.padY),new Paint(Paint.FILTER_BITMAP_FLAG));
        int[] pixels=new int[SIDE*SIDE];thumb.getPixels(pixels,0,SIDE,0,0,SIDE,SIDE);thumb.recycle();
        ByteBuffer input=ByteBuffer.allocateDirect(pixels.length*12).order(ByteOrder.nativeOrder());
        for(int p:pixels){input.putFloat((Color.red(p)-127.5f)/127.5f);input.putFloat((Color.green(p)-127.5f)/127.5f);input.putFloat((Color.blue(p)-127.5f)/127.5f);}
        input.rewind();
        try(AssetFileDescriptor fd=assets.openFd("photo-analysis/deeplab_v3.tflite");
                FileInputStream stream=new FileInputStream(fd.getFileDescriptor());
                Interpreter net=new Interpreter(stream.getChannel().map(FileChannel.MapMode.READ_ONLY,fd.getStartOffset(),fd.getLength()),
                        new Interpreter.Options().setNumThreads(2))){
            ByteBuffer output=ByteBuffer.allocateDirect(net.getOutputTensor(0).numBytes()).order(ByteOrder.nativeOrder());
            net.run(input,output);output.rewind();FloatBuffer values=output.asFloatBuffer();values.rewind();
            for(int i=0;i<pixels.length;i++){
                int best=0;float max=Float.NEGATIVE_INFINITY;
                for(int k=0;k<21;k++){float v=values.get();if(v>max){max=v;best=k;}}
                a.mask[i]=best==CAT && i%SIDE>=a.padX && i%SIDE<SIDE-a.padX && i/SIDE>=a.padY && i/SIDE<SIDE-a.padY;
            }
        }
        int catPixels=0;for(boolean selected:a.mask)if(selected)catPixels++;
        a.hasCat=catPixels>=110;
        if(!a.hasCat)return a;
        a.face=new CatFaceDetector(assets).find(photo,a);
        // A close-up can extend beyond the 24:24 detector window on both sides.
        // Use a portrait-sized search only when the animal fills most of the photo.
        float coverage=catPixels/(photo.getWidth()*a.scale*photo.getHeight()*a.scale);
        if(coverage>.64f && (a.face==null || a.face.width()<photo.getWidth()*.36f)){
            float width=photo.getWidth()*.91f,cx=photo.getWidth()*.51f;
            float top=photo.getHeight()*.405f-width*.43f;
            a.face=new RectF(cx-width/2,top,cx+width/2,top+width);
            a.portraitSearch=true;
        }
        if(a.face!=null)a.suggestions=a.suggest();
        return a;
    }
    boolean inside(float x,float y){
        if(x<0||y<0||x>=photo.getWidth()||y>=photo.getHeight())return false;
        int ix=Math.min(SIDE-1,(int)(padX+x*scale)),iy=Math.min(SIDE-1,(int)(padY+y*scale));
        return mask[iy*SIDE+ix];
    }
    private int pixel(float x,float y){
        return photo.getPixel(Math.max(0,Math.min(photo.getWidth()-1,Math.round(x))),Math.max(0,Math.min(photo.getHeight()-1,Math.round(y))));
    }
    private static int luma(int p){return (77*Color.red(p)+150*Color.green(p)+29*Color.blue(p))>>8;}
    private PointF[] suggest(){
        float w=face.width();PointF[] p=new PointF[3];
        for(int side=0;side<2;side++){
            float cx=face.left+w*(side==0?.28f:.72f),cy=face.top+w*.43f;
            if(portraitSearch)cx=photo.getWidth()*(side==0?.365f:.70f);
            float best=-10000;PointF pupil=null;
            float window=w*(portraitSearch?.075f:.10f);
            int[] ring=new int[12];
            for(float y=cy-window;y<=cy+window;y+=Math.max(1,w/150))for(float x=cx-window;x<=cx+window;x+=Math.max(1,w/150)){
                if(!inside(x,y))continue;
                float rad=w*.012f;
                float core=(luma(pixel(x,y))+luma(pixel(x+rad,y))+luma(pixel(x-rad,y))+luma(pixel(x,y-rad))+luma(pixel(x,y+rad)))/5f;
                for(int k=0;k<ring.length;k++){
                    double a=k*Math.PI/6;
                    ring[k]=luma(pixel(x+w*.041f*(float)Math.cos(a),y+w*.037f*(float)Math.sin(a)));
                }
                Arrays.sort(ring);
                // A pupil has an extended dark centre and brighter iris on several sides.
                // A single dark fur stripe or lid often passes a two-point contrast check.
                float score=ring[3]-1.30f*core-200*(Math.abs(x-cx)+Math.abs(y-cy))/w;
                if(score>best){best=score;pupil=new PointF(x,y);}
            }
            if(best<8 || pupil==null)return null;
            float max=-10000;
            for(int k=0;k<24;k++){
                double angle=k*Math.PI/12;float x=pupil.x+(float)Math.cos(angle)*w*.045f,y=pupil.y+(float)Math.sin(angle)*w*.034f;
                int col=pixel(x,y),r=Color.red(col),g=Color.green(col),b=Color.blue(col);
                int light=luma(col),chroma=Math.max(r,Math.max(g,b))-Math.min(r,Math.min(g,b));
                float score=chroma*.8f-Math.abs(light-145)*.55f-Math.abs(y-pupil.y)*80/w;
                if(score>max){max=score;p[side]=new PointF(x,y);}
            }
        }
        float gap=p[1].x-p[0].x;
        if(gap<9 || Math.abs(p[1].y-p[0].y)>gap*.40f)return null;
        float targetX=face.centerX(),targetY=face.bottom+w*.34f;
        if(!portraitSearch){
            double tx=0,ty=0;int count=0;
            for(int i=0;i<mask.length;i++)if(mask[i]){
                float px=(i%SIDE-padX)/scale,py=(i/SIDE-padY)/scale;
                if(py>face.bottom){tx+=px;ty+=py;count++;}
            }
            if(count>100){targetX=(float)(tx/count);targetY=(float)(ty/count);}
        }
        float best=-Float.MAX_VALUE;
        for(int y=2;y<SIDE-2;y+=2)for(int x=2;x<SIDE-2;x+=2){
            if(!mask[y*SIDE+x])continue;
            float px=(x+.5f-padX)/scale,py=(y+.5f-padY)/scale;
            if(py<(p[0].y+p[1].y)/2+gap*.32f)continue;
            int support=0;for(int k=0;k<8;k++){double a=k*Math.PI/4;if(inside(px+(float)Math.cos(a)*gap*.42f,py+(float)Math.sin(a)*gap*.42f))support++;}
            float value=support*.17f-(float)Math.hypot(px-targetX,py-targetY)/w;
            if(value>best){best=value;p[2]=new PointF(px,py);}
        }
        return p[2]==null?null:p;
    }
    CatTraits measure(PointF l,PointF r,PointF flank){
        CatTraits t=new CatTraits();float dx=r.x-l.x,dy=r.y-l.y,gap=(float)Math.hypot(dx,dy);
        float ux=dx/gap,uy=dy/gap,mx=(l.x+r.x)/2,my=(l.y+r.y)/2;
        measureEye(t,0,l,gap,ux,uy);measureEye(t,1,r,gap,ux,uy);
        float span=0,depth=0;
        for(int s:new int[]{-1,1}){
            for(float k=.45f;k<1.65f;k+=.025f){if(!inside(mx+s*k*dx-uy*gap*.18f,my+s*k*dy+ux*gap*.18f))break;span+=.025f;}
            for(float k=.2f;k<1.3f;k+=.025f){if(!inside(mx+s*.25f*dx+uy*k*gap,my+s*.25f*dy-ux*k*gap))break;depth+=.0125f;}
        }
        if(span>.1f){t.faceW=CatTraits.limit((.9f+span)/2.12f,.80f,1.23f);}
        if(depth>.1f)t.faceH=CatTraits.limit((.2f+depth)/.90f,.82f,1.18f);
        // Follow only the connected animal containing the selected flank.
        int sx=Math.min(256,Math.max(0,(int)(padX+flank.x*scale))),sy=Math.min(256,Math.max(0,(int)(padY+flank.y*scale)));
        int seed=sy*SIDE+sx;if(!mask[seed])return t;
        boolean[] part=new boolean[mask.length];int[] queue=new int[mask.length];int n=1;queue[0]=seed;part[seed]=true;
        int minX=sx,maxX=sx,minY=sy,maxY=sy;
        for(int i=0;i<n;i++){
            int k=queue[i],x=k%SIDE,y=k/SIDE;minX=Math.min(minX,x);maxX=Math.max(maxX,x);minY=Math.min(minY,y);maxY=Math.max(maxY,y);
            for(int j=0;j<4;j++){int xx=x+(j==0?-1:j==1?1:0),yy=y+(j==2?-1:j==3?1:0);
                if(xx<0||xx>=SIDE||yy<0||yy>=SIDE)continue;int q=yy*SIDE+xx;
                if(!part[q]&&mask[q]){part[q]=true;queue[n++]=q;}
            }
        }
        float eyesY=padY+my*scale,g=gap*scale,below=maxY-eyesY;
        if(below<g*1.65f || maxY>=SIDE-padY-3 || n<110)return t;
        int from=(int)(eyesY+below*.39f),to=(int)(eyesY+below*.64f);
        float widths=0;int rows=0;
        for(int y=Math.max(0,from);y<=Math.min(SIDE-1,to);y++){
            int width=0;for(int x=minX;x<=maxX;x++)if(part[y*SIDE+x])width++;
            if(width>g*.65f){widths+=width;rows++;}
        }
        if(rows==0)return t;
        t.bodySeen=true;
        t.bodyW=CatTraits.limit((float)Math.sqrt(widths/rows/g/2.65f),.78f,1.25f);
        t.bodyH=CatTraits.limit((float)Math.sqrt(below/g/3.8f),.80f,1.22f);
        // Separate the visible toe groups near the ground. Ignore a merged
        // silhouette or long tail when a foot cannot be isolated.
        int y=maxY,bestL=-1,bestR=-1;
        float nearest=Float.MAX_VALUE;
        for(int row=maxY-1;row>=Math.max(from,maxY-Math.max(4,Math.round(g*.65f)));row--)for(int x=minX;x<=maxX;){
            if(!part[row*SIDE+x]){x++;continue;}int left=x;while(x<=maxX && part[row*SIDE+x])x++;
            float width=x-left,distance=Math.abs((left+x)*.5f-(padX+mx*scale));
            if(width<Math.max(2,g*.13f) || width>g*1.45f)continue;
            float score=distance*.4f+Math.abs(width-g*.54f)+Math.abs(maxY-row-g*.21f)*.9f;
            if(score<nearest){bestL=left;bestR=x;y=row;nearest=score;}
        }
        if(bestL>=0){
            int[] rs=new int[100],gs=new int[100],bs=new int[100];int count=0;
            for(int j=0;j<8;j++)for(int i=0;i<8;i++){
                int xx=(int)(bestL+(bestR-bestL)*(.2+.6*i/7)),yy=y+(j-3)*Math.max(1,(maxY-y)/5);
                if(yy<0||yy>=SIDE||!part[yy*SIDE+xx])continue;
                int col=pixel((xx+.5f-padX)/scale,(yy+.5f-padY)/scale);
                rs[count]=Color.red(col);gs[count]=Color.green(col);bs[count++]=Color.blue(col);
            }
            if(count>=12){
                Arrays.sort(rs,0,count);Arrays.sort(gs,0,count);Arrays.sort(bs,0,count);
                t.pawColor=Color.rgb(rs[count/2],gs[count/2],bs[count/2]);t.pawSeen=true;
                t.pawW=CatTraits.limit((float)Math.sqrt((bestR-bestL)/g/.54f),.77f,1.25f);
            }
        }
        return t;
    }
    private void measureEye(CatTraits t,int side,PointF iris,float gap,float ux,float uy){
        int base=pixel(iris.x,iris.y);float weight=0,sx=0,sy=0,sxx=0,syy=0,sxy=0;
        int fur=(luma(pixel(iris.x,iris.y-gap*.21f))+luma(pixel(iris.x,iris.y+gap*.21f)))/2;
        for(int j=-10;j<=10;j++)for(int i=-15;i<=15;i++){
            float x=i*.019f,y=j*.018f;int col=pixel(iris.x+gap*(ux*x-uy*y),iris.y+gap*(uy*x+ux*y));
            int d=Math.abs(Color.red(col)-Color.red(base))+Math.abs(Color.green(col)-Color.green(base))+Math.abs(Color.blue(col)-Color.blue(base));
            float v=Math.max(CatTraits.limit((fur-luma(col)-10)/65f,0,1),CatTraits.limit(1-d/100f,0,1));
            v*=Math.max(0,1-x*x/.10f-y*y/.047f);
            weight+=v;sx+=v*x;sy+=v*y;sxx+=v*x*x;syy+=v*y*y;sxy+=v*x*y;
        }
        if(weight<9)return;
        float xx=Math.max(.0001f,sxx/weight-sx*sx/(weight*weight)),yy=Math.max(.0001f,syy/weight-sy*sy/(weight*weight));
        t.eyeW[side]=CatTraits.limit((float)Math.sqrt(xx)/.111f,.75f,1.27f);
        t.eyeH[side]=CatTraits.limit((float)Math.sqrt(yy)/.074f,.69f,1.31f);
        t.tilt[side]=CatTraits.limit((sxy/weight-sx*sy/(weight*weight))/xx,-.27f,.27f);
    }
}
