package com.valuewander.yeopjaricat;

import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.graphics.RectF;
import java.io.BufferedInputStream;
import java.io.DataInputStream;
import java.io.IOException;
import java.util.ArrayList;

/** Evaluates the OpenCV frontal-cat LBP cascade against an integral-image pyramid. */
final class CatFaceDetector {
    private final int[][] boxes;
    private final Stage[] stages;
    private static final class Stage {
        float threshold;
        int[] features, bits;
        float[] votes;
    }
    CatFaceDetector(AssetManager assets)throws IOException {
        try(DataInputStream in=new DataInputStream(new BufferedInputStream(assets.open("photo-analysis/face.lbp")))){
            boxes=new int[in.readInt()][4];
            for(int[] box:boxes)for(int i=0;i<4;i++)box[i]=in.readUnsignedByte();
            stages=new Stage[in.readInt()];
            for(int i=0;i<stages.length;i++){
                Stage s=stages[i]=new Stage();s.threshold=in.readFloat();
                int n=in.readInt();s.features=new int[n];s.bits=new int[n*8];s.votes=new float[n*2];
                for(int j=0;j<n;j++){
                    s.features[j]=in.readInt();
                    for(int k=0;k<8;k++)s.bits[j*8+k]=in.readInt();
                    s.votes[j*2]=in.readFloat();s.votes[j*2+1]=in.readFloat();
                }
            }
        }
    }
    private static int sum(int[] ii,int start,int w,int hs){
        return ii[start]+ii[start+hs+w]-ii[start+w]-ii[start+hs];
    }
    private boolean hit(int[] ii,int stride,int start,int[] offsets){
        for(Stage s:stages){
            float score=0;
            for(int j=0;j<s.features.length;j++){
                int f=s.features[j], o=start+offsets[f], w=boxes[f][2], h=boxes[f][3]*stride;
                int c=sum(ii,o+h+w,w,h), code=0;
                if(sum(ii,o,w,h)>=c)code|=128;
                if(sum(ii,o+w,w,h)>=c)code|=64;
                if(sum(ii,o+2*w,w,h)>=c)code|=32;
                if(sum(ii,o+h+2*w,w,h)>=c)code|=16;
                if(sum(ii,o+2*h+2*w,w,h)>=c)code|=8;
                if(sum(ii,o+2*h+w,w,h)>=c)code|=4;
                if(sum(ii,o+2*h,w,h)>=c)code|=2;
                if(sum(ii,o+h,w,h)>=c)code|=1;
                boolean member=(s.bits[j*8+(code>>>5)] & (1<<(code&31)))!=0;
                score+=s.votes[j*2+(member?0:1)];
            }
            if(score < s.threshold-1e-5f)return false;
        }
        return true;
    }
    private static final class Group {
        float x,y,size;int n;
        void add(float px,float py,float s){n++;x+=(px-x)/n;y+=(py-y)/n;size+=(s-size)/n;}
    }
    RectF find(Bitmap image,CatPhotoAnalysis mask){
        int width=image.getWidth(),height=image.getHeight();
        ArrayList<Group> groups=new ArrayList<>();
        for(float scale=Math.max(1,Math.max(width,height)/380f); Math.min(width,height)/scale>=24;scale*=1.12f){
            int w=Math.round(width/scale),h=Math.round(height/scale),stride=w+1;
            Bitmap small=Bitmap.createScaledBitmap(image,w,h,true);
            int[] pixels=new int[w*h],ii=new int[stride*(h+1)],offsets=new int[boxes.length];
            small.getPixels(pixels,0,w,0,0,w,h);if(small!=image)small.recycle();
            for(int y=0;y<h;y++){int row=0;for(int x=0;x<w;x++){
                int p=pixels[y*w+x];row+=(Color.red(p)*77+Color.green(p)*150+Color.blue(p)*29)>>8;
                ii[(y+1)*stride+x+1]=ii[y*stride+x+1]+row;
            }}
            for(int i=0;i<boxes.length;i++)offsets[i]=boxes[i][1]*stride+boxes[i][0];
            for(int y=0;y<=h-24;y+=2)for(int x=0;x<=w-24;x+=2){
                float cx=(x+12)*scale,cy=(y+12)*scale;
                if(!mask.inside(cx,cy)||!hit(ii,stride,y*stride+x,offsets))continue;
                float sz=24*scale;Group best=null;
                for(Group g:groups)if(Math.abs(cx-g.x)<g.size*.27f && Math.abs(cy-g.y)<g.size*.27f && sz>g.size*.62f && sz<g.size*1.65f){best=g;break;}
                if(best==null){best=new Group();groups.add(best);}best.add(cx,cy,sz);
            }
        }
        Group best=null;
        for(Group g:groups)if(g.n>=2 && (best==null||g.n*Math.sqrt(g.size)>best.n*Math.sqrt(best.size)))best=g;
        return best==null?null:new RectF(best.x-best.size/2,best.y-best.size/2,best.x+best.size/2,best.y+best.size/2);
    }
}
