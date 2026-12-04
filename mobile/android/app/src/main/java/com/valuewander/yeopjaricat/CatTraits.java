package com.valuewander.yeopjaricat;

import android.graphics.Color;
import java.nio.ByteBuffer;
import android.util.Base64;

/** Proportions relative to the neutral illustration. A missing measurement stays at one. */
final class CatTraits {
    final float[] eyeW={1,1},eyeH={1,1},tilt={0,0};
    float faceW=1,faceH=1,bodyW=1,bodyH=1,pawW=1;
    int pawColor;
    boolean bodySeen,pawSeen;
    static float limit(float x,float min,float max){return Math.max(min,Math.min(max,x));}
    String encode(){
        ByteBuffer b=ByteBuffer.allocate(49);
        for(int i=0;i<2;i++)b.putFloat(eyeW[i]).putFloat(eyeH[i]).putFloat(tilt[i]);
        b.putFloat(faceW).putFloat(faceH).putFloat(bodyW).putFloat(bodyH).putFloat(pawW).putInt(pawColor);
        b.put((byte)((bodySeen?1:0)|(pawSeen?2:0)));
        return Base64.encodeToString(b.array(),Base64.NO_WRAP);
    }
    static CatTraits decode(String text){
        byte[] data=Base64.decode(text,Base64.NO_WRAP);
        if(data.length!=49)throw new IllegalArgumentException("Invalid photo measurements");
        ByteBuffer b=ByteBuffer.wrap(data);
        CatTraits t=new CatTraits();
        for(int i=0;i<2;i++){t.eyeW[i]=read(b,.6f,1.5f);t.eyeH[i]=read(b,.6f,1.5f);t.tilt[i]=read(b,-.4f,.4f);}
        t.faceW=read(b,.7f,1.3f);t.faceH=read(b,.7f,1.3f);
        t.bodyW=read(b,.7f,1.3f);t.bodyH=read(b,.7f,1.3f);t.pawW=read(b,.7f,1.3f);
        t.pawColor=b.getInt();int flags=b.get()&255;
        if(flags>3)throw new IllegalArgumentException("Invalid photo flags");
        t.bodySeen=(flags&1)!=0;t.pawSeen=(flags&2)!=0;return t;
    }
    private static float read(ByteBuffer b,float lo,float hi){
        float f=b.getFloat();if(!Float.isFinite(f)||f<lo||f>hi)throw new IllegalArgumentException("Invalid photo ratio");return f;
    }
}
