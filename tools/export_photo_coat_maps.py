"""Register photo textures to the baked Snowdrop artwork; never alter the animation clocks."""
import gzip
import json
import struct
import sys
from pathlib import Path

import cv2
import numpy as np
from PIL import Image


def components(mask, minimum):
    count, _, stats, centers = cv2.connectedComponentsWithStats(mask.astype('uint8'))
    return [(center, area, w, h) for center, (_, _, w, h, area) in
            zip(centers[1:count], stats[1:count]) if area >= minimum]


def landmarks(pixels, reference):
    r, g, b, a = pixels.astype(np.int16).transpose(2, 0, 1)
    # Pink inner ears give a stable head anchor even during a blink.
    ears = components((a > 160) & (r-g > 25) & (r-b > 16) & (r > 125), 3)
    eyes = components((a > 160) & (np.maximum.reduce([r, g, b]) < 65), 4)
    h, w = a.shape
    scale = reference * .30
    pairs = []
    for i, (p, area, ew, eh) in enumerate(eyes):
        if ew > eh*2.4 or eh > ew*2.3:
            continue
        for q, other, qw, qh in eyes[i+1:]:
            left, right = sorted((p, q), key=lambda c: c[0])
            gap = right[0]-left[0]
            if not scale*.36 < gap < scale*1.7 or abs(right[1]-left[1]) > gap*.7:
                continue
            if min(area, other) < max(area, other)*.17 or qw > qh*2.4:
                continue
            center = (left+right)*.5
            score = abs(np.log(gap/scale)) + abs(np.log((area+1)/(other+1)))*.27
            score += abs(left[1]-right[1])/gap*.7 - min(1,(area+other)/(scale*scale*.22))
            if not any(c[1] < center[1]-gap*.28 and abs(c[0]-center[0]) < gap*1.8 for c, *_ in ears):
                score += 1.5
            pairs.append((score,left,right))
    if pairs:
        _, l, r = min(pairs, key=lambda pair: pair[0])
        return np.r_[l,r], True
    # Ear estimate used to follow the head through longer sleep and eating clips.
    pair = [(p,q) for p,ap,_,_ in ears for q,aq,_,_ in ears
            if scale*.6 < q[0]-p[0] < scale*2.4 and abs(q[1]-p[1]) < scale*.65
            and min(ap,aq) > max(3,max(ap,aq)*.16)]
    if pair:
        l,r=min(pair,key=lambda t:(t[0][1]+t[1][1])*.6+abs(t[1][0]-t[0][0]-1.65*scale))
        mid=(l+r)/2 + [0,min(scale*.94,h*.3)]
        return np.r_[mid-(r-l)*.31,mid+(r-l)*.31],False
    white=(a>128)&(r>160)&(abs(r-b)<24)
    yy,xx=np.nonzero(white)
    cx=np.median(xx) if len(xx) else w*.5
    cy=np.quantile(yy,.34) if len(yy) else h*.4
    return np.array([cx-scale/2,cy,cx+scale/2,cy]),False


def coordinates(pixels, pose, reference, cat):
    r,g,b,a=pixels.astype(np.int16).transpose(2,0,1)
    h,w=a.shape
    l, right=pose.reshape(2,2)
    dx,dy=right-l
    distance=max(3,np.hypot(dx,dy))
    yy,xx=np.mgrid[:h,:w]
    x,y=xx-(l[0]+right[0])/2,yy-(l[1]+right[1])/2
    u=(x*dx+y*dy)/distance**2
    v=(y*dx-x*dy)/distance**2
    # Only the pale fur material is textured. Colored ears, nose and props keep their paint.
    low=np.minimum.reduce([r,g,b])
    chroma=np.maximum.reduce([r,g,b])-low
    weight=np.clip((low-85)/70,0,1)*np.clip((55-chroma)/32,0,1)*cat
    # The dark eye, its white catchlight, nose and lash line are source features.
    for cx in (-.5,.5):
        eye=((u-cx)/.24)**2+(v/.24)**2
        weight *= np.clip((eye-.55)/.6,0,1)
    fur=(weight>.01)&(a>0)
    face=(u/1.05)**2+((v+.18)/1.02)**2 < 1
    def index(x,y):
        return np.rint(np.clip(x,0,1)*63).astype('uint16') + 64*np.rint(np.clip(y,0,1)*63).astype('uint16')
    tex=np.where(face,3+index(.5+u/2.1,(v+1.2)/2.12),
                 4099+index(.5+x/max(reference,1),.5+(y-reference*.25)/max(reference,1)))
    out=np.where(fur,tex,0).astype('uint16')
    # Stencil the iris pigment only, preserving pupil, glint and eyelid.
    for side, cx in enumerate((-.5,.5)):
        inside=((u-cx)/.29)**2+(v/.30)**2 < 1
        pigment=((r>b+9)&(g>=b)&(r>=g))|((b>r+7)&(g>=r-3))
        out[inside & pigment & (a>32)] = 1+side
    weight[(out==1)|(out==2)]=1
    return out,np.rint(weight*255).astype('uint8')


def registered_cat(pixels, frame, cream, other, action):
    # Furniture and food are painted into these frames. The two retained
    # coat passes share a world anchor and original prop paint.
    if action not in {'tower','scratch','box','fish','eat','toy','treat','ball-pounce'}:
        return np.ones(pixels.shape[:2],np.float32)
    x,y,w,h=other['rect']
    source=cream[other['page']][y:y+h,x:x+w]
    dx,dy=np.rint(np.subtract(frame['anchor'],other['anchor'])).astype(int)
    aligned=cv2.warpAffine(source,np.float32([[1,0,dx],[0,1,dy]]),(pixels.shape[1],pixels.shape[0]))
    red,green,blue=aligned[:,:,:3].astype(np.int16).transpose(2,0,1)
    snow=pixels[:,:,:3].astype(np.int16)
    lost=(red-blue)-(snow[:,:,0]-snow[:,:,2])
    pigment=np.clip((lost-4)/18,0,1)*np.clip((green-blue)/10,0,1)*(aligned[:,:,3]>50)
    support=cv2.GaussianBlur(cv2.dilate(pigment.astype('float32'),np.ones((7,7),np.uint8)),(0,0),1.25)
    return np.clip(support,0,1)


def shape_record(frame, pixels, points, cat, reference, paw, protected):
    x,y,w,h=frame['rect']
    alpha=pixels[:,:,3]
    solid=(alpha>95)&(cat>.32)
    yy,xx=np.nonzero(solid)
    bx=float(np.median(xx)) if len(xx) else w*.5
    sole=float(np.quantile(yy,.995)) if len(yy) else h-1
    mid_eye=(points[:2]+points[2:])/2
    lower=solid & (np.arange(h)[:,None]>mid_eye[1]+reference*.10)
    ly,lx=np.nonzero(lower)
    if len(lx): bx=float(np.median(lx))
    paws=[]
    if len(lx) and sole>mid_eye[1]+reference*.30:
        contact=lower & (np.arange(h)[:,None]>sole-reference*.10)
        for center,area,pw,ph in sorted(components(contact,4),key=lambda c:-c[1]):
            if reference*.045<pw<reference*.52 and len(paws)<3:
                paws.append((*center,max(3,pw*.60),max(3,ph*.95)))
    if paw:
        px=frame['anchor'][0]+paw[0]*reference/110
        py=frame['anchor'][1]-paw[1]*reference/110
        if 0<=px<w and 0<=py<h and solid[int(py),int(px)] and all(np.hypot(px-a,py-b)>reference*.10 for a,b,_,_ in paws):
            paws.append((px,py,reference*.085,reference*.08))
    row=struct.pack('>4H7fB',x,y,w,h,*points,bx,sole,reference,len(paws))
    for p in paws:row+=struct.pack('>4f',*p)
    if protected:
        # Permit transparent surroundings to deform with the subject, while
        # pinning the original furniture/food during the mesh transform.
        support=cv2.dilate((solid*255).astype('uint8'),np.ones((7,7),'uint8'))
        support[(alpha>80)&(cat<.10)]=0
        yy=np.rint(np.linspace(0,h-1,19)).astype(int)
        xx=np.rint(np.linspace(0,w-1,19)).astype(int)
        row+=support[np.ix_(yy,xx)].tobytes()
    return row


def export(directory, shapes_only=False):
    out=directory/'photo-coats'
    out.mkdir(exist_ok=True)
    for path in sorted(directory.glob('c10-*.json')):
        spec=json.loads(path.read_text(encoding='utf-8'))
        pages=[np.asarray(Image.open(directory/p['file']).convert('RGBA')) for p in spec['pages']]
        reference=spec['reference_height']
        frames=spec['frames']
        other=json.loads((directory/path.name.replace('c10-','c0-',1)).read_text(encoding='utf-8'))
        cream=[np.asarray(Image.open(directory/p['file']).convert('RGBA')) for p in other['pages']]
        poses=[]
        seen={}
        confidence={}
        for i,f in enumerate(frames):
            x,y,w,h=f['rect']
            key=(f['page'],x,y)
            if key not in seen:
                pixels=pages[f['page']][y:y+h,x:x+w]
                oi=round(i*(len(other['frames'])-1)/max(1,len(frames)-1))
                cat=registered_cat(pixels,f,cream,other['frames'][oi],spec['name'])
                confidence[key]=cat
                isolated=pixels.copy()
                isolated[:,:,3][cat<.08]=0
                seen[key]=landmarks(isolated,reference)
            points,found=seen[key]
            poses.append((points-np.tile(f['anchor'],2),found))
        # Interpolate through short blinks in anchored world coordinates. Do
        # not bridge a long turn or occlusion with a frozen face.
        anchors=np.array([p for p,_ in poses])
        valid=np.flatnonzero([ok for _,ok in poses])
        for i in range(len(anchors)):
            if poses[i][1] or not len(valid):
                continue
            j=np.searchsorted(valid,i)
            if j and j<len(valid) and valid[j]-valid[j-1]<=18:
                a,b=valid[j-1:j+1]
                anchors[i]=anchors[a]+(anchors[b]-anchors[a])*(i-a)/(b-a)
        masks=[np.zeros(p.shape[:2],np.uint16) for p in pages]
        weights=[np.zeros(p.shape[:2],np.uint8) for p in pages]
        written=set()
        rigs=[[] for _ in pages]
        protected=spec['name'] in {'tower','scratch','box','fish','eat','toy','treat','ball-pounce'}
        for i,f in enumerate(frames):
            x,y,w,h=f['rect']
            key=f['page'],x,y
            if key in written:
                continue
            written.add(key)
            points=anchors[i]+np.tile(f['anchor'],2)
            index=f['page']
            pixels=pages[index][y:y+h,x:x+w]
            paw=spec['paws'][i] if i<len(spec.get('paws',[])) else None
            rigs[index].append(shape_record(f,pixels,points,confidence[key],reference,paw,protected))
            if shapes_only:continue
            material,weight=coordinates(pages[index][y:y+h,x:x+w],points,reference,confidence[key])
            masks[index][y:y+h,x:x+w]=material
            weights[index][y:y+h,x:x+w]=weight
        for meta,mask,weight,rig in zip(spec['pages'],masks,weights,rigs):
            record=struct.pack('>HB',len(rig),protected)+b''.join(rig)
            (out/(meta['file']+'.rig')).write_bytes(gzip.compress(record,mtime=0))
            if shapes_only:continue
            # High and low bytes compress well separately; little-endian independent.
            encoded=(mask>>8).astype('uint8').tobytes()+mask.astype('uint8').tobytes()+weight.tobytes()
            # AAPT strips the .gz suffix and expands its contents during packaging.
            (out/(meta['file']+'.uvz')).write_bytes(gzip.compress(encoded,compresslevel=4,mtime=0))


if __name__=='__main__':
    export(Path(__file__).resolve().parents[1]/'mobile/android/app/src/main/assets/motions','--shapes-only' in sys.argv)

