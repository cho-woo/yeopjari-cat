package com.valuewander.yeopjaricat;

import android.app.Activity;
import android.app.Instrumentation;
import android.content.Intent;
import android.content.IntentFilter;
import android.graphics.Bitmap;
import android.graphics.PointF;
import android.net.Uri;
import android.os.Bundle;
import android.os.SystemClock;
import android.view.MotionEvent;
import android.view.View;
import java.io.File;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;

/** Use the scikit-image Chelsea sample (451 x 300) in the target's external files/photo-input.png. */
final class PhotoCatReview {
    private final MotionSmoke test;
    PhotoCatReview(MotionSmoke test){this.test=test;}

    private void tap(PhotoCatActivity.Landmarks view,float x,float y){
        long now=SystemClock.uptimeMillis();
        for(int type:new int[]{MotionEvent.ACTION_DOWN,MotionEvent.ACTION_UP}){
            MotionEvent e=MotionEvent.obtain(now,now,type,x,y,0);
            view.dispatchTouchEvent(e);e.recycle();
        }
    }
    void run() throws Exception {
        MainActivity app=test.activity;
        File fixture=new File(app.getExternalFilesDir(null),"photo-input.png");
        test.check(fixture.length()>1000,"Missing Chelsea photo fixture");
        IntentFilter filter=new IntentFilter(Intent.ACTION_OPEN_DOCUMENT);
        filter.addAction("android.provider.action.PICK_IMAGES");filter.addCategory(Intent.CATEGORY_OPENABLE);filter.addDataType("image/*");
        Instrumentation.ActivityMonitor picker=test.addMonitor(filter,new Instrumentation.ActivityResult(Activity.RESULT_OK,
                new Intent().setData(Uri.fromFile(fixture))),true);
        Instrumentation.ActivityMonitor monitor=test.addMonitor(PhotoCatActivity.class.getName(),null,false);
        test.click("내 고양이 사진 등록");
        PhotoCatActivity editor=(PhotoCatActivity)test.waitForMonitorWithTimeout(monitor,10000);
        test.check(editor!=null,"Photo registration did not open");
        View save=test.named(editor.getWindow().getDecorView(),"이 고양이로 적용");
        test.waitFor(()->save.isEnabled()||test.named(editor.getWindow().getDecorView(),"사진 왼쪽 눈에서 색이 보이는 홍채를 톡 눌러 주세요.")!=null,"Photo analysis did not finish");
        if(save.isEnabled()){
            View correct=test.named(editor.getWindow().getDecorView(),"위치 다시 짚기");
            test.check(correct!=null,"Automatic landmarks could not be corrected");
            test.runOnMainSync(correct::performClick);
        }
        java.util.ArrayList<View> views=new java.util.ArrayList<>();
        editor.getWindow().getDecorView().findViewsWithText(views,"고양이 사진에서 눈과 몸통 위치 선택",View.FIND_VIEWS_WITH_CONTENT_DESCRIPTION);
        PhotoCatActivity.Landmarks view=(PhotoCatActivity.Landmarks)views.get(0);
        test.waitFor(()->view.isLaidOut()&&view.getWidth()>0&&view.getHeight()>0,"Photo view not laid out");
        test.runOnMainSync(()->{
            view.fit();
            for(float[] pt:new float[][]{{150,112},{328,135},{60,211}})
                tap(view,view.area.left+pt[0]*view.area.width()/451,view.area.top+pt[1]*view.area.height()/300);
            test.check(editor.points.size()==3,"Photo landmarks received "+editor.points.size());
        });
        test.waitFor(save::isEnabled,"Personalized preview not rendered");
        test.waitForIdleSync();
        CountDownLatch drawn=new CountDownLatch(1);
        test.runOnMainSync(()->save.postOnAnimation(()->save.postOnAnimation(drawn::countDown)));
        test.check(drawn.await(5,TimeUnit.SECONDS),"Preview not presented");
        SystemClock.sleep(180);
        test.shot("photo-cat-preview");
        test.runOnMainSync(save::performClick);
        test.waitFor(()->app.settings.prefs.getString(PhotoCoat.PREF,"").startsWith("v2.")&&app.settings.coat()==PhotoCoat.ID&&app.preview.scene.actors[0].coat==PhotoCoat.ID,"Photo character not selected");
        test.removeMonitor(monitor);test.removeMonitor(picker);
        String original=app.settings.prefs.getString(PhotoCoat.PREF,"");
        test.check(PhotoCoat.decode(original)!=null,"Appearance did not survive serialization");
        test.check(original.startsWith("v2.")&&PhotoCoat.decode(original).encode().equals(original),"Measurements lost on save");
        checkMeasurements(app,fixture,"portrait",false);
        checkMeasurements(app,new File(app.getExternalFilesDir(null),"full-body-cat.jpg"),"full-body",true);
        Bitmap blank=Bitmap.createBitmap(120,160,Bitmap.Config.ARGB_8888);blank.eraseColor(0xffc3d6d6);
        test.check(!CatPhotoAnalysis.inspect(app.getAssets(),blank).hasCat,"An empty background was accepted");
        blank.recycle();
        MotionLibrary lib=MotionLibrary.get(app);
        MotionLibrary.Clip[] neutral=new MotionLibrary.Clip[2];
        test.runOnMainSync(()->{neutral[0]=lib.neutral(PhotoCoat.ID);neutral[1]=lib.neutral(10);});
        test.check(!neutral[0].pages[0].sameAs(neutral[1].pages[0]),"Photo appearance identical to snow");
        int count=0;
        for(String filename:app.getAssets().list("motions")){
            if(!filename.startsWith("c10-")||!filename.endsWith(".json"))continue;
            String action=filename.substring(4,filename.length()-5);
            CountDownLatch ready=new CountDownLatch(1);MotionLibrary.Clip[] clip={null};
            test.runOnMainSync(()->lib.request(PhotoCoat.ID,action,c->{clip[0]=c;ready.countDown();}));
            test.check(ready.await(35,TimeUnit.SECONDS)&&clip[0]!=null&&clip[0].spec.getInt("coat")==PhotoCoat.ID,action);
            count++;
        }
        test.check(count>=44,"Incomplete source library");
        ActionParityReview rig=new ActionParityReview(test);
        rig.configure(PhotoCoat.ID,PhotoCoat.ID);
        for(String action:new String[]{"run","jump","ball-pounce"}){
            test.runOnMainSync(()->rig.scene.command(action));
            rig.sweep("photo/"+action,()->!rig.scene.actors[0].busy()&&!rig.scene.actors[1].busy());
            test.check(action.equals(rig.scene.actors[0].finishedOwner)&&action.equals(rig.scene.actors[1].finishedOwner),"Incomplete "+action);
        }
        long pairs=rig.scene.socialCount;
        test.runOnMainSync(()->rig.scene.social("paw",0));rig.sweep("photo/pair/paw",()->rig.scene.socialCount>pairs);
        test.runOnMainSync(()->{
            PetScene home=HomeSceneStore.get(app);
            test.check(home.actors[0].coat==PhotoCoat.ID&&home.actors[1].coat==PhotoCoat.ID,"Home did not use photo cats");
            Bitmap demo=Bitmap.createBitmap(80,60,Bitmap.Config.ARGB_8888);demo.eraseColor(0xff404040);
            for(int x=15;x<=25;x++)for(int y=15;y<=25;y++)demo.setPixel(x,y,0xff00aa33);
            for(int x=45;x<=55;x++)for(int y=15;y<=25;y++)demo.setPixel(x,y,0xff3099ff);
            PhotoCoat other=PhotoCoat.sample(demo,new PointF(20,20),new PointF(50,20),new PointF(40,45));
            app.settings.put(PhotoCoat.PREF,other.encode());
            MotionLibrary.Clip recolored=lib.neutral(PhotoCoat.ID);
            test.check(!recolored.pages[0].sameAs(neutral[0].pages[0]),"Replacing photo reused stale neutral");
            boolean green=false,blue=false;
            Bitmap sprite=recolored.pages[0];
            for(int y=0;y<sprite.getHeight();y++)for(int x=0;x<sprite.getWidth();x++){
                int p=sprite.getPixel(x,y),r=android.graphics.Color.red(p),g=android.graphics.Color.green(p),b=android.graphics.Color.blue(p);
                if(x<sprite.getWidth()/2 && g>r+50&&g>b+50)green=true;
                if(x>=sprite.getWidth()/2 && b>r+80&&b>g+30)blue=true;
            }
            test.check(green&&blue,"Independent iris colors were not painted");
            app.settings.put(PhotoCoat.PREF,original);app.preview.reload();
        });
        Bundle out=new Bundle();out.putString("stream","PHOTO_CAT_PASSED clips="+count+" actors=2 run,jump,ball-pounce,pair,odd-eyes,replacement");
        test.finish(-1,out);
    }
    private void checkMeasurements(MainActivity app,File file,String name,boolean full)throws Exception{
        Bitmap image=PhotoCatActivity.readPhoto(app.getContentResolver(),Uri.fromFile(file));
        CatPhotoAnalysis analysis=CatPhotoAnalysis.inspect(app.getAssets(),image);
        PointF[] p=analysis.suggestions;
        System.out.println("PHOTO_FEATURES "+name+" face="+analysis.face+" automatic="+(p!=null));
        android.util.Log.i("PhotoIdentity",name+" face="+analysis.face+" points="+java.util.Arrays.toString(p));
        test.check(p!=null,name+" automatic landmark detection failed");
        if(!full){
            test.check(p[0].x>=139&&p[0].x<=201&&p[0].y>=87&&p[0].y<=142,"Left iris outside photographed eye");
            test.check(p[1].x>=296&&p[1].x<=341&&p[1].y>=112&&p[1].y<=160,"Right iris outside photographed eye");
        }
        PhotoCoat coat=PhotoCoat.sample(image,p[0],p[1],p[2],analysis);
        CatTraits t=coat.traits;
        android.util.Log.i("PhotoIdentity",name+" face="+t.faceW+","+t.faceH+" eyes="+java.util.Arrays.toString(t.eyeW)+"/"+java.util.Arrays.toString(t.eyeH)+" body="+t.bodySeen+","+t.bodyW+","+t.bodyH+" paw="+t.pawSeen+","+t.pawW);
        test.check(t.bodySeen==full && (!full || t.pawSeen),name+" visible body/feet measurements");
        PhotoCoat colors=PhotoCoat.decode(coat.encode().split("\\.")[1]);
        test.check(colors!=null && colors.traits==null && PhotoCoat.decode(colors.encode())!=null,"Legacy colors unavailable");
        Bitmap[] poses=new Bitmap[2];
        for(int i=0;i<2;i++){
            android.graphics.BitmapFactory.Options o=new android.graphics.BitmapFactory.Options();o.inMutable=true;
            try(java.io.InputStream in=app.getAssets().open("motions/c10-neutral.webp")){
                poses[i]=android.graphics.BitmapFactory.decodeStream(in,null,o);
            }
            (i==0?colors:coat).apply(app.getAssets(),"c10-neutral.webp",poses[i]);
            try(java.io.FileOutputStream out=new java.io.FileOutputStream(new File(app.getExternalFilesDir(null),name+"-"+i+".png"))){
                poses[i].compress(Bitmap.CompressFormat.PNG,100,out);
            }
        }
        int changed=0;
        for(int y=0;y<poses[0].getHeight();y++)for(int x=0;x<poses[0].getWidth();x++){
            int a=poses[0].getPixel(x,y)>>>24,b=poses[1].getPixel(x,y)>>>24;
            if(Math.abs(a-b)>60)changed++;
        }
        test.check(changed>20,name+" had no silhouette change ("+changed+")");
    }
}

