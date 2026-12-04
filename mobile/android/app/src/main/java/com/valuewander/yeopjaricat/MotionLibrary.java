package com.valuewander.yeopjaricat;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.ColorSpace;
import android.graphics.Paint;
import android.graphics.Rect;
import android.os.Handler;
import android.os.Looper;
import android.util.LruCache;
import org.json.JSONArray;
import org.json.JSONObject;
import java.io.InputStream;
import java.io.ByteArrayOutputStream;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.concurrent.PriorityBlockingQueue;
import java.util.concurrent.atomic.AtomicLong;
import java.util.concurrent.ThreadPoolExecutor;
import java.util.concurrent.TimeUnit;

final class MotionLibrary {
    // Cache a projection of the original walk clip, retaining its frame IDs and anchors.
    static final String WALK_RECOVERY="walk-outro";
    interface Ready { void accept(Clip clip); }
    enum Entry { INTRO, GAIT, OUTRO }
    static final class Clip {
        final JSONObject spec;
        final Bitmap[] pages;
        // The decoder publishes each finished bitmap before increasing this watermark.
        volatile int readyPages;
        volatile boolean loadFailed;
        final int[] bufferedPages=new int[Entry.values().length];
        final int[] frames, times;
        final int loopStart, loopEnd, loopMs, durationMs;
        final float reference, stride;
        final boolean frontFacing;
        final int glanceEnd;
        final float[][] paws;
        final int[][] rectangles;
        final float[][] anchors;
        final int[] page;
        final Rect sourceRect=new Rect();
        final android.graphics.RectF poseRect=new android.graphics.RectF();
        float left=Float.POSITIVE_INFINITY,top=Float.POSITIVE_INFINITY,right=Float.NEGATIVE_INFINITY,bottom=Float.NEGATIVE_INFINITY;
        Clip(JSONObject spec, Bitmap[] pages, boolean outroOnly) throws Exception {
            this.spec=spec; this.pages=pages;readyPages=pages.length;
            // These front portraits have no travel or directional contact.
            // Mirroring them after a run swaps the anatomical eyes and blaze.
            switch(spec.optString("name")){
                case "neutral":case "idle-breathe":case "watch":case "ear-flick":
                case "tail-raise":case "loaf":case "peek":case "sneeze":case "yawn":
                case "sleep-talk":case "hang":case "pride":case "sniff":case "look-down":
                case "balance":case "startled":case "touch-hiss":case "treat":
                case "groom":case "knead":case "sleep":case "settle":case "eat":
                    frontFacing=true;break;
                default:frontFacing=false;
            }
            glanceEnd=spec.optInt("glance_end",0);
            reference=(float)spec.getDouble("reference_height"); stride=(float)spec.optDouble("stride_pixels",0);
            JSONArray points=spec.optJSONArray("paws");
            paws=points==null?new float[0][2]:new float[points.length()][2];
            for(int i=0;i<paws.length;i++)for(int k=0;k<2;k++)paws[i][k]=(float)points.getJSONArray(i).getDouble(k);
            JSONObject sequence=spec.getJSONObject("sequence");
            ArrayList<Integer> frameList=new ArrayList<>(), timeList=new ArrayList<>();
            if(!outroOnly)append(sequence.getJSONArray("intro"),frameList,timeList);
            loopStart=frameList.size();
            if(!outroOnly)append(sequence.getJSONArray("loop"),frameList,timeList);
            loopEnd=frameList.size();
            append(sequence.getJSONArray("outro"),frameList,timeList);
            frames=frameList.stream().mapToInt(Integer::intValue).toArray();
            times=timeList.stream().mapToInt(Integer::intValue).toArray();
            int total=0; for(int i=loopStart;i<loopEnd;i++) total+=times[i]; loopMs=total;
            durationMs=java.util.Arrays.stream(times).sum();
            JSONArray all=spec.getJSONArray("frames");
            rectangles=new int[all.length()][4]; anchors=new float[all.length()][2]; page=new int[all.length()];
            for(int i=0;i<all.length();i++) {
                JSONObject f=all.getJSONObject(i); page[i]=f.getInt("page");
                for(int k=0;k<4;k++) rectangles[i][k]=f.getJSONArray("rect").getInt(k);
                for(int k=0;k<2;k++) anchors[i][k]=(float)f.getJSONArray("anchor").getDouble(k);
                left=Math.min(left,-anchors[i][0]);top=Math.min(top,-anchors[i][1]);right=Math.max(right,rectangles[i][2]-anchors[i][0]);bottom=Math.max(bottom,rectangles[i][3]-anchors[i][1]);
            }
            bufferedPages[Entry.INTRO.ordinal()]=openingPages(0);
            bufferedPages[Entry.GAIT.ordinal()]=openingPages(loopStart<loopEnd?loopStart:0);
            bufferedPages[Entry.OUTRO.ordinal()]=openingPages(Math.min(loopEnd,frames.length-1));
        }
        private int openingPages(int start){
            int count=0,ms=0;
            for(int i=start;i<frames.length && ms<650;i++){
                count=Math.max(count,page[frames[i]]+1);ms+=times[i];
            }
            return count;
        }
        private static void append(JSONArray array, ArrayList<Integer> frames, ArrayList<Integer> times) throws Exception {
            for(int i=0;i<array.length();i++) { JSONObject step=array.getJSONObject(i);frames.add(step.getInt("frame"));times.add(step.getInt("ms")); }
        }
        MotionClock clock() { return new MotionClock(frames,times,loopStart,loopEnd); }
        boolean hasFrame(int frame){return page[frame]<readyPages;}
        int displayFacing(int facing){return frontFacing?1:facing;}
        int bytes() { int n=0;for(Bitmap b:pages)if(b!=null)n+=b.getAllocationByteCount();return n; }
        void paint(Canvas canvas, int frame, float x, float floor, float height, int facing, Paint paint) {
            int[] r=rectangles[frame]; float scale=height/reference;
            int saved=canvas.save();
            if(displayFacing(facing)<0)canvas.scale(-1,1,x,floor);
            sourceRect.set(r[0],r[1],r[0]+r[2],r[1]+r[3]);
            float left=x-anchors[frame][0]*scale,top=floor-anchors[frame][1]*scale;
            poseRect.set(left,top,left+r[2]*scale,top+r[3]*scale);
            canvas.drawBitmap(pages[page[frame]],sourceRect,poseRect,paint);
            canvas.restoreToCount(saved);
        }
    }
    @android.annotation.SuppressLint("StaticFieldLeak") // Only the application context is retained, never an Activity.
    private static MotionLibrary instance;
    static synchronized MotionLibrary get(Context c) { if(instance==null)instance=new MotionLibrary(c.getApplicationContext());return instance; }
    final Context context;
    private final PriorityBlockingQueue<Runnable> jobs=new PriorityBlockingQueue<>();
    private final AtomicLong nextOrder=new AtomicLong();
    final ThreadPoolExecutor worker=new ThreadPoolExecutor(1,1,0,TimeUnit.MILLISECONDS,jobs,
        task->new Thread(()->{android.os.Process.setThreadPriority(android.os.Process.THREAD_PRIORITY_BACKGROUND);task.run();},"cat-atlas"));
    final Handler main=new Handler(Looper.getMainLooper());
    final HashMap<Integer,Clip> neutrals=new HashMap<>();
    final HashMap<String,Load> waiting=new HashMap<>();
    // A displayed recovery pose can outlive the LRU entry. Reuse its atlas when
    // either scene requests it again, without keeping discarded poses alive.
    private final HashMap<String,java.lang.ref.WeakReference<Clip>> displayed=new HashMap<>();
    final LruCache<String,Clip> cache=new LruCache<>(Math.min(48*1024*1024,(int)(Runtime.getRuntime().maxMemory()/5))) {
        @Override protected int sizeOf(String key,Clip clip){return clip.bytes();}
        @Override protected void entryRemoved(boolean evicted,String key,Clip old,Clip replacement){
            if(evicted)displayed.put(key,new java.lang.ref.WeakReference<>(old));
        }
    };
    private MotionLibrary(Context context) { this.context=context; }
    private String appearance="";
    private int generation;
    private PhotoCoat photoCoat;
    private void refreshPhoto(){
        String current=context.getSharedPreferences(PetSettings.FILE,Context.MODE_PRIVATE).getString(PhotoCoat.PREF,"");
        if(!appearance.equals(current)){
            appearance=current;photoCoat=PhotoCoat.decode(current);generation++;
            neutrals.remove(PhotoCoat.ID);
        }
    }
    Clip neutral(int coat){
        if(coat==PhotoCoat.ID)refreshPhoto();
        if(!neutrals.containsKey(coat))try{
            Decoder decoder=new Decoder(coat,"neutral",coat==PhotoCoat.ID?photoCoat:null);
            while(decoder.hasMore())decoder.readPage();
            neutrals.put(coat,decoder.clip);
        }catch(Exception e){android.util.Log.e("YeopjariCat","Cannot load initial cat",e);}
        return neutrals.get(coat);
    }
    private final class Decoder {
        final Clip clip;
        final JSONArray pages;
        final boolean[] needed;
        final PhotoCoat material;
        final PhotoCoat.Workspace scratch;
        final BitmapFactory.Options options=new BitmapFactory.Options();
        int next;
        Decoder(int coat,String action,PhotoCoat material)throws Exception{
            this.material=material;
            scratch=material==null?null:new PhotoCoat.Workspace();
            boolean outroOnly=WALK_RECOVERY.equals(action);
            String source=outroOnly?"walk":action;
            if(coat==PhotoCoat.ID)coat=10;
            JSONObject spec;
            try(InputStream in=context.getAssets().open("motions/c"+coat+"-"+source+".json")){
                ByteArrayOutputStream bytes=new ByteArrayOutputStream();
                byte[] buffer=new byte[4096];int read;
                while((read=in.read(buffer))!=-1)bytes.write(buffer,0,read);
                spec=new JSONObject(new String(bytes.toByteArray(),StandardCharsets.UTF_8));
            }
            if(material!=null)spec.put("coat",PhotoCoat.ID);
            pages=spec.getJSONArray("pages");
            clip=new Clip(spec,new Bitmap[pages.length()],outroOnly);
            clip.readyPages=0;
            needed=new boolean[pages.length()];
            if(outroOnly){for(int frame:clip.frames)needed[clip.page[frame]]=true;}
            else java.util.Arrays.fill(needed,true);
            options.inPreferredConfig=Bitmap.Config.ARGB_8888;
            options.inPreferredColorSpace=ColorSpace.get(ColorSpace.Named.SRGB);
            options.inScaled=false;options.inMutable=material!=null;
        }
        boolean hasMore(){return next<needed.length;}
        void readPage()throws Exception{
            while(hasMore()&&!needed[next])next++;
            if(hasMore()){
                String filename=pages.getJSONObject(next).getString("file");
                try(InputStream in=context.getAssets().open("motions/"+filename)){
                    Bitmap bitmap=BitmapFactory.decodeStream(in,null,options);
                    if(bitmap==null)throw new IllegalStateException("Cannot decode "+filename);
                    if(material!=null)material.apply(context.getAssets(),filename,bitmap,scratch);
                    bitmap.prepareToDraw();
                    clip.pages[next++]=bitmap;
                }
            }
            clip.readyPages=next;
        }
    }
    // Decode one atlas at a time. Visible cats take turns, with speculative
    // clips running to completion only when neither cat is waiting.
    private final class Load implements Runnable,Comparable<Load> {
        final int coat;
        final String action,key;
        final PhotoCoat material;
        final ArrayList<Ready> listeners=new ArrayList<>();
        final java.util.EnumMap<Entry,ArrayList<Ready>> openingListeners=new java.util.EnumMap<>(Entry.class);
        volatile boolean requested;
        Decoder decoder;
        long order;
        int priority(){return requested?0:decoder==null?2:1;}
        @Override public int compareTo(Load other){
            int rank=Integer.compare(priority(),other.priority());
            return rank!=0?rank:Long.compare(order,other.order);
        }
        void enqueue(){order=nextOrder.getAndIncrement();worker.execute(this);}
        Clip opening;
        Load(int coat,String action,String key){this.coat=coat;this.action=action;this.key=key;material=coat==PhotoCoat.ID?photoCoat:null;}
        void offerOpening(Clip value){
            opening=value;
            for(Entry entry:Entry.values()){
                if(value!=null && value.readyPages<value.bufferedPages[entry.ordinal()])continue;
                ArrayList<Ready> ready=openingListeners.remove(entry);
                if(ready!=null)for(Ready listener:ready)listener.accept(value);
            }
        }
        public void run(){
            Clip clip=null;
            boolean urgent=requested;
            try{
                if(urgent)android.os.Process.setThreadPriority(android.os.Process.THREAD_PRIORITY_DEFAULT);
                if(decoder==null)decoder=new Decoder(coat,action,material);
                Clip current=decoder.clip;
                int previous=current.readyPages;
                decoder.readPage();
                for(int threshold:current.bufferedPages)if(previous<threshold && current.readyPages>=threshold){
                    main.post(()->offerOpening(current));break;
                }
                if(decoder.hasMore()){enqueue();return;}
                clip=current;
            }catch(Exception e){android.util.Log.e("YeopjariCat","Motion load failed: "+key,e);}
            finally{if(urgent)android.os.Process.setThreadPriority(android.os.Process.THREAD_PRIORITY_BACKGROUND);}
            Clip result=clip;
            main.post(()->{
                waiting.remove(key);
                if(result==null && opening!=null)opening.loadFailed=true;
                if(result!=null)cache.put(key,result);
                offerOpening(result);
                for(Ready listener:listeners)listener.accept(result);
            });
        }
    }
    void request(int coat,String action,Ready callback){schedule(coat,action,callback,true,null);}
    void playOpening(int coat,String action,Entry entry,Ready callback){schedule(coat,action,callback,true,entry);}
    void preload(int coat,String action,Ready callback){schedule(coat,action,callback,false,null);}
    private void schedule(int coat,String action,Ready callback,boolean current,Entry entry){
        if(coat==PhotoCoat.ID)refreshPhoto();
        String prefix=coat==PhotoCoat.ID?"photo"+generation+":":coat+":";
        if(WALK_RECOVERY.equals(action)){
            String full=prefix+"walk";
            Clip resident=cache.get(full);
            if(resident!=null){if(callback!=null)callback.accept(resident);return;}
            if(waiting.containsKey(full))action="walk";
        }
        String key=prefix+action;
        Clip found=cache.get(key);
        if(found==null){
            java.lang.ref.WeakReference<Clip> ref=displayed.remove(key);
            if(ref!=null){found=ref.get();if(found!=null)cache.put(key,found);}
        }
        if(found!=null){if(callback!=null)callback.accept(found);return;}
        Load job=waiting.get(key);
        if(job==null){
            job=new Load(coat,action,key);
            waiting.put(key,job);
            job.requested=current;job.enqueue();
        }else if(current && !job.requested){
            boolean queued=jobs.remove(job);
            job.requested=true;
            if(queued)job.enqueue();
        }
        if(callback!=null){
            if(entry==null)job.listeners.add(callback);
            else if(job.opening!=null && job.opening.readyPages>=job.opening.bufferedPages[entry.ordinal()])callback.accept(job.opening);
            else job.openingListeners.computeIfAbsent(entry,k->new ArrayList<>()).add(callback);
        }
    }
}
