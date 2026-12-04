package com.valuewander.yeopjaricat;

import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import java.io.DataInputStream;
import java.io.IOException;
import java.util.zip.GZIPInputStream;

/** Per-pose landmarks in the source atlas. The pose, anchor and clock remain owned by the clip. */
final class PhotoRig {
    private static final int CELLS=18;
    private final Frame[] frames;
    private static final class Frame {
        int x,y,w,h;
        float lx,ly,rx,ry,bodyX,sole,reference;
        float[] paws;
        byte[] support;
    }
    PhotoRig(AssetManager assets,String filename) throws IOException {
        try(DataInputStream in=new DataInputStream(new GZIPInputStream(assets.open("motions/photo-coats/"+filename+".rig")))){
            frames=new Frame[in.readUnsignedShort()];
            boolean protectedProps=in.readBoolean();
            for(int i=0;i<frames.length;i++){
                Frame f=frames[i]=new Frame();
                f.x=in.readUnsignedShort();f.y=in.readUnsignedShort();f.w=in.readUnsignedShort();f.h=in.readUnsignedShort();
                f.lx=in.readFloat();f.ly=in.readFloat();f.rx=in.readFloat();f.ry=in.readFloat();
                f.bodyX=in.readFloat();f.sole=in.readFloat();f.reference=in.readFloat();
                f.paws=new float[in.readUnsignedByte()*4];
                for(int k=0;k<f.paws.length;k++)f.paws[k]=in.readFloat();
                if(protectedProps){f.support=new byte[(CELLS+1)*(CELLS+1)];in.readFully(f.support);}
            }
        }
    }
    void markPaws(byte[] mask,int width,int n){
        for(Frame f:frames)for(int k=0;k<f.paws.length;k+=4){
            float cx=f.paws[k],cy=f.paws[k+1],rx=f.paws[k+2],ry=f.paws[k+3];
            for(int y=Math.max(0,(int)(cy-ry));y<Math.min(f.h,Math.ceil(cy+ry));y++){
                for(int x=Math.max(0,(int)(cx-rx));x<Math.min(f.w,Math.ceil(cx+rx));x++){
                    int index=(f.y+y)*width+f.x+x;
                    if(mask[2*n+index]==0 || (((mask[index]&63)<<8)|(mask[n+index]&255))<3)continue;
                    float dx=(x-cx)/rx,dy=(y-cy)/ry;
                    int tint=Math.max(0,Math.min(3,Math.round(4*(1-dx*dx-dy*dy))));
                    if(tint>((mask[index]&255)>>>6))mask[index]=(byte)((mask[index]&63)|(tint<<6));
                }
            }
        }
    }
    private static float falloff(float radiusSquared){
        float x=CatTraits.limit((1-radiusSquared)*1.8f,0,1);
        return x*x*(3-2*x);
    }
    private static void vertices(Frame f,CatTraits t,float[] out){
        float vx=f.rx-f.lx,vy=f.ry-f.ly,gap=Math.max(4,(float)Math.hypot(vx,vy));
        float ux=vx/gap,uy=vy/gap,cx=(f.lx+f.rx)*.5f,cy=(f.ly+f.ry)*.5f;
        float fit=1;
        for(int iy=0;iy<=CELLS;iy++)for(int ix=0;ix<=CELLS;ix++){
            int index=iy*(CELLS+1)+ix;float x=f.w*ix/(float)CELLS,y=f.h*iy/(float)CELLS;
            float u=((x-cx)*ux+(y-cy)*uy)/gap,v=(-(x-cx)*uy+(y-cy)*ux)/gap;
            float head=falloff(u*u/2.5f+(v+.18f)*(v+.18f)/1.95f);
            float du=(t.faceW-1)*u*gap*head,dv=(t.faceH-1)*v*gap*head;
            for(int side=0;side<2;side++){
                float a=u-(side==0?-.5f:.5f);
                float w=falloff(a*a/.24f+v*v/.18f);
                du+=(t.eyeW[side]-1)*a*gap*w;
                dv+=((t.eyeH[side]-1)*v+t.tilt[side]*a)*gap*w;
            }
            float dx=du*ux-dv*uy,dy=du*uy+dv*ux;
            if(t.bodySeen){
                dx+=(t.bodyW-1)*(x-f.bodyX)*(1-head);
                dy+=(t.bodyH-1)*(y-f.sole)*(1-.72f*head);
            }
            if(t.pawSeen)for(int k=0;k<f.paws.length;k+=4){
                float px=x-f.paws[k],py=y-f.paws[k+1],rx=f.paws[k+2]*1.65f,ry=f.paws[k+3]*1.65f;
                dx+=(t.pawW-1)*px*falloff(px*px/(rx*rx)+py*py/(ry*ry));
            }
            float support=f.support==null?1:(f.support[index]&255)/255f;
            float px=x+dx*support,py=y+dy*support;
            out[2*index]=px;out[2*index+1]=py;
            if(px<0)fit=Math.min(fit,f.bodyX/(f.bodyX-px));
            if(px>f.w)fit=Math.min(fit,(f.w-f.bodyX)/(px-f.bodyX));
            if(py<0)fit=Math.min(fit,f.sole/(f.sole-py));
            if(py>f.h)fit=Math.min(fit,(f.h-f.sole)/(py-f.sole));
        }
        // Fit the entire silhouette around its grounded position; clamping single
        // vertices would flatten wide ears or a round cheek against the atlas edge.
        for(int i=0;i<out.length/2;i++){
            float support=f.support==null?1:(f.support[i]&255)/255f;
            float localFit=1+(fit-1)*support;
            out[i*2]=f.bodyX+(out[i*2]-f.bodyX)*localFit;
            out[i*2+1]=f.sole+(out[i*2+1]-f.sole)*localFit;
        }
    }
    void warp(Bitmap page,CatTraits t){
        Bitmap source=page.copy(Bitmap.Config.ARGB_8888,false);
        Canvas dest=new Canvas(page);page.eraseColor(0);
        Paint paint=new Paint(Paint.FILTER_BITMAP_FLAG);
        float[] mesh=new float[(CELLS+1)*(CELLS+1)*2];
        try{
            for(Frame f:frames){
                Bitmap sprite=Bitmap.createBitmap(source,f.x,f.y,f.w,f.h);
                vertices(f,t,mesh);int save=dest.save();dest.translate(f.x,f.y);
                dest.clipRect(0,0,f.w,f.h);
                dest.drawBitmapMesh(sprite,CELLS,CELLS,mesh,0,null,0,paint);
                dest.restoreToCount(save);
                if(sprite!=source)sprite.recycle();
            }
        }finally{source.recycle();}
    }
}
