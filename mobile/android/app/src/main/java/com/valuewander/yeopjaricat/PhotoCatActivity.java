package com.valuewander.yeopjaricat;

import android.app.Activity;
import android.content.Intent;
import android.content.ContentResolver;
import android.graphics.*;
import androidx.exifinterface.media.ExifInterface;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.MediaStore;
import android.view.*;
import android.widget.*;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/** Creates a local appearance profile and lets the owner correct the detected landmarks. */
public final class PhotoCatActivity extends Activity {
    private static final int PICK=71;
    private static final String[] STEPS={"사진 왼쪽 눈에서 색이 보이는 홍채를 톡 눌러 주세요.",
            "사진 오른쪽 눈에서도 동공 옆의 홍채를 눌러 주세요.",
            "몸통에서 대표 털무늬가 잘 보이는 곳을 눌러 주세요."};
    private final ExecutorService worker=Executors.newSingleThreadExecutor();
    final ArrayList<PointF> points=new ArrayList<>();
    private Uri uri;
    private Bitmap photo;
    private PhotoCoat result;
    private CatPhotoAnalysis analysis;
    private boolean manual;
    private Landmarks canvas;
    private TextView status;
    private ImageView preview;
    private Button undo,save;
    private int version;
    int dp(int value){return Math.round(value*getResources().getDisplayMetrics().density);}
    @Override public void onCreate(Bundle state){
        super.onCreate(state);
        LinearLayout root=new LinearLayout(this);root.setOrientation(LinearLayout.VERTICAL);
        root.setBackgroundColor(0xfffaf7f2);root.setPadding(dp(16),dp(10),dp(16),dp(8));
        root.setOnApplyWindowInsetsListener((v,insets)->{
            root.setPadding(dp(16)+insets.getSystemWindowInsetLeft(),dp(10)+insets.getSystemWindowInsetTop(),
                    dp(16)+insets.getSystemWindowInsetRight(),dp(8)+insets.getSystemWindowInsetBottom());return insets;
        });
        TextView title=new TextView(this);title.setText("내 고양이 만들기");title.setTextSize(23);title.setTextColor(MainActivity.INK);root.addView(title);
        status=new TextView(this);status.setTextSize(15);status.setTextColor(MainActivity.INK);status.setPadding(0,dp(8),0,dp(8));status.setAccessibilityLiveRegion(View.ACCESSIBILITY_LIVE_REGION_POLITE);root.addView(status);
        canvas=new Landmarks();root.addView(canvas,new LinearLayout.LayoutParams(-1,0,1));
        preview=new ImageView(this);preview.setScaleType(ImageView.ScaleType.FIT_CENTER);preview.setContentDescription("사진에서 만든 고양이 미리보기");root.addView(preview,new LinearLayout.LayoutParams(-1,dp(104)));
        LinearLayout bar=new LinearLayout(this);root.addView(bar);
        Button pick=button(bar,"다른 사진");pick.setOnClickListener(v->choose());
        undo=button(bar,"한 단계 뒤로");undo.setOnClickListener(v->{
            if(!manual && points.size()==3)points.clear();
            else if(!points.isEmpty())points.remove(points.size()-1);
            manual=true;version++;result=null;refresh();
        });
        save=button(bar,"이 고양이로 적용");save.setOnClickListener(v->{
            if(result!=null){setResult(RESULT_OK,new Intent().putExtra(PhotoCoat.PREF,result.encode()));finish();}
        });
        setContentView(root);refresh();
        if(state!=null && state.getString("uri")!=null){
            manual=state.getBoolean("manual");
            float[] picked=state.getFloatArray("points");
            if(picked!=null)for(int i=0;i+1<picked.length;i+=2)points.add(new PointF(picked[i],picked[i+1]));
            load(Uri.parse(state.getString("uri")));
        }else if(state==null)choose();
    }
    private Button button(LinearLayout row,String label){
        Button b=new Button(this);b.setText(label);b.setTextSize(13);b.setAllCaps(false);
        row.addView(b,new LinearLayout.LayoutParams(0,-2,1));return b;
    }
    private void choose(){
        Intent pick=new Intent(Intent.ACTION_OPEN_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE).setType("image/*");
        if(Build.VERSION.SDK_INT>=33){
            Intent gallery=new Intent(MediaStore.ACTION_PICK_IMAGES).setType("image/*");
            if(gallery.resolveActivity(getPackageManager())!=null)pick=gallery;
        }
        try{startActivityForResult(pick,PICK);}catch(android.content.ActivityNotFoundException e){status.setText("이 기기에서 사진 선택기를 열 수 없어요.");}
    }
    @Override protected void onActivityResult(int request,int code,Intent data){
        super.onActivityResult(request,code,data);
        if(request!=PICK)return;
        if(code==RESULT_OK && data!=null && data.getData()!=null){points.clear();manual=false;load(data.getData());}
        else if(photo==null && uri==null)finish();
    }
    private void load(Uri selected){
        uri=selected;photo=null;analysis=null;result=null;int ticket=++version;refresh();status.setText("사진에서 고양이의 눈과 윤곽을 찾고 있어요…");
        worker.execute(()->{
            try{
                Bitmap image=readPhoto(getContentResolver(),selected);
                CatPhotoAnalysis found=CatPhotoAnalysis.inspect(getAssets(),image);
                runOnUiThread(()->{
                    if(ticket!=version||isDestroyed())return;
                    photo=image;analysis=found;
                    if(!manual && points.isEmpty() && found.suggestions!=null)java.util.Collections.addAll(points,found.suggestions);
                    if(points.isEmpty())manual=true;
                    refresh();if(points.size()==3)generate();
                });
            }catch(Exception e){runOnUiThread(()->{if(ticket!=version)return;uri=null;points.clear();refresh();status.setText("사진을 읽을 수 없어요. 다른 사진을 골라 주세요.");});}
        });
    }
    static Bitmap readPhoto(ContentResolver resolver,Uri uri)throws IOException{
        if(Build.VERSION.SDK_INT>=28){
            return ImageDecoder.decodeBitmap(ImageDecoder.createSource(resolver,uri),(decoder,info,source)->{
                int w=info.getSize().getWidth(),h=info.getSize().getHeight();
                float scale=Math.min(1,1200f/Math.max(w,h));
                decoder.setTargetSize(Math.max(1,Math.round(w*scale)),Math.max(1,Math.round(h*scale)));
                decoder.setAllocator(ImageDecoder.ALLOCATOR_SOFTWARE);
                decoder.setTargetColorSpace(ColorSpace.get(ColorSpace.Named.SRGB));
            });
        }
        BitmapFactory.Options options=new BitmapFactory.Options();options.inJustDecodeBounds=true;
        try(InputStream in=resolver.openInputStream(uri)){BitmapFactory.decodeStream(in,null,options);}
        options.inSampleSize=1;
        while(Math.max(options.outWidth,options.outHeight)/options.inSampleSize>1200)options.inSampleSize*=2;
        options.inJustDecodeBounds=false;Bitmap image;
        try(InputStream in=resolver.openInputStream(uri)){image=BitmapFactory.decodeStream(in,null,options);}
        if(image==null)throw new IOException("Image decode failed");
        Matrix transform=new Matrix();
        try(InputStream in=resolver.openInputStream(uri)){
            ExifInterface exif=new ExifInterface(in);
            if(exif.isFlipped())transform.setScale(-1,1);
            transform.postRotate(exif.getRotationDegrees());
        }catch(IOException unsupported){/* Formats without EXIF use the decoded orientation. */}
        return transform.isIdentity()?image:Bitmap.createBitmap(image,0,0,image.getWidth(),image.getHeight(),transform,true);
    }
    private void refresh(){
        status.setText(photo==null?"양쪽 눈이 보이는 사진을 골라 주세요. 전신 사진은 몸과 발도 반영해요.":
                !analysis.hasCat?"고양이 윤곽을 찾지 못했어요. 고양이가 선명한 다른 사진을 골라 주세요.":points.size()<3?STEPS[points.size()]:
                result==null?"고양이 모습을 만들고 있어요…":result.traits.pawSeen?"눈매·얼굴형·털무늬와 발을 확인해 주세요.":
                result.traits.bodySeen?"눈매·얼굴형·체형을 반영했어요. 발은 기본 모습이에요.":"눈매·얼굴형·털무늬를 반영했어요. 몸과 발은 전신 사진에서 더 잘 보여요.");
        undo.setText(!manual && points.size()==3?"위치 다시 짚기":"한 단계 뒤로");
        undo.setEnabled(photo!=null&&!points.isEmpty());save.setEnabled(result!=null);
        preview.setVisibility(result==null?View.GONE:View.VISIBLE);canvas.invalidate();
    }
    private void generate(){
        final int ticket=++version;Bitmap image=photo;CatPhotoAnalysis measured=analysis;
        PointF l=points.get(0),r=points.get(1),body=points.get(2);
        worker.execute(()->{
            try{
                PhotoCoat coat=PhotoCoat.sample(image,l,r,body,measured);
                BitmapFactory.Options opts=new BitmapFactory.Options();opts.inMutable=true;
                Bitmap cat;
                try(InputStream in=getAssets().open("motions/c10-neutral.webp")){cat=BitmapFactory.decodeStream(in,null,opts);}
                coat.apply(getAssets(),"c10-neutral.webp",cat);
                runOnUiThread(()->{if(ticket!=version||isDestroyed())return;result=coat;preview.setImageBitmap(cat);refresh();});
            }catch(Exception e){
                android.util.Log.w("PhotoCat","Could not create coat preview",e);
                runOnUiThread(()->{if(ticket!=version)return;points.clear();refresh();status.setText(e instanceof IllegalArgumentException?e.getMessage():"미리보기를 만들지 못했어요. 다시 시도해 주세요.");});
            }
        });
    }
    @Override protected void onSaveInstanceState(Bundle b){
        super.onSaveInstanceState(b);if(uri!=null)b.putString("uri",uri.toString());
        float[] values=new float[2*points.size()];
        for(int i=0;i<points.size();i++){values[2*i]=points.get(i).x;values[2*i+1]=points.get(i).y;}
        b.putFloatArray("points",values);b.putBoolean("manual",manual);
    }
    @Override protected void onDestroy(){version++;worker.shutdownNow();super.onDestroy();}

    final class Landmarks extends View{
        final RectF area=new RectF();
        final Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG|Paint.FILTER_BITMAP_FLAG);
        Landmarks(){super(PhotoCatActivity.this);setContentDescription("고양이 사진에서 눈과 몸통 위치 선택");}
        void fit(){
            float s=Math.min(getWidth()/(float)photo.getWidth(),getHeight()/(float)photo.getHeight());
            float w=photo.getWidth()*s,h=photo.getHeight()*s;
            area.set((getWidth()-w)/2,(getHeight()-h)/2,(getWidth()+w)/2,(getHeight()+h)/2);
        }
        @Override protected void onDraw(Canvas c){
            if(photo==null)return;fit();paint.setStyle(Paint.Style.FILL);paint.setColor(Color.WHITE);c.drawBitmap(photo,null,area,paint);
            for(PointF p:points){
                float x=area.left+p.x/photo.getWidth()*area.width(),y=area.top+p.y/photo.getHeight()*area.height();
                paint.setStyle(Paint.Style.STROKE);paint.setStrokeWidth(dp(3));paint.setColor(0xff514266);c.drawCircle(x,y,dp(7),paint);
                paint.setStrokeWidth(dp(1));paint.setColor(Color.WHITE);c.drawCircle(x,y,dp(7),paint);
            }
        }
        @Override public boolean onTouchEvent(android.view.MotionEvent e){
            if(photo==null||analysis==null||!analysis.hasCat||points.size()>=3)return false;
            if(e.getActionMasked()!=MotionEvent.ACTION_UP)return true;
            fit();if(!area.contains(e.getX(),e.getY()))return true;performClick();
            PointF p=new PointF((e.getX()-area.left)*photo.getWidth()/area.width(),(e.getY()-area.top)*photo.getHeight()/area.height());
            if(!analysis.inside(p.x,p.y)){status.setText("고양이 안쪽을 눌러 주세요. "+STEPS[points.size()]);return true;}
            points.add(p);
            refresh();if(points.size()==3)generate();return true;
        }
        @Override public boolean performClick(){super.performClick();return true;}
    }
}

