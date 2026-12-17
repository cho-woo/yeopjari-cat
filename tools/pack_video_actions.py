#!/usr/bin/env python3
"""Bake the retained Dropshot videos into registered, transparent app atlases.

Authoring requires NumPy, OpenCV and Pillow. Runtime import and verification use
the standard library. Each character/action has one scale. Only the jump's
recorded screen translation is removed because Box2D supplies world movement.
"""
from __future__ import annotations

import hashlib
import argparse
import json
import subprocess
from io import BytesIO
from pathlib import Path

import cv2
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
DIRECTORY = ROOT / 'assets/video-actions'
CELL = 320
ROOT_POINT = (160, 240)
REFERENCE_HEIGHT = 96
PNG_OPTIMIZER = None
RESOURCE = {'groom': 113, 'punch': 117, 'jump': 119, 'knead': 440, 'reach': 441}
RESOURCE.update({'ball':430,'toy':431,'brake':432,'slide':433,'stumble':434,'climb':435})
RESOURCE['fish']=116
RESOURCE['fly']=436
RESOURCE['turn']=437
RESOURCE['cursor-pounce']=438
RESOURCE.update({'walk':400,'run':401,'eat':118})
RESOURCE['sleep']=114
RESOURCE['settle']=439
RESOURCE.update({'tail-chase':450,'roll':451})
# Seated idle gestures. The seven numbers after the two paw films are free.
IDLE_GESTURES=('yawn','ear-flick','greet','loaf','sneeze','sniff')
RESOURCE.update({name:442+index for index,name in enumerate(IDLE_GESTURES)})
# More seated gestures (2026-12-17). 450/451 already hold tail chase and roll.
IDLE_GESTURES_V42=('watch','look-down','peek','pride','balance','idle-breathe','sleep-talk','startled')
RESOURCE.update(dict(zip(IDLE_GESTURES_V42,(448,449,452,453,454,455,456,457))))
SOURCE_ACTION = {'groom': 'wipe', 'punch': 'punch', 'jump': 'jump', 'knead': 'knead', 'reach': 'reach'}
SOURCE_ACTION.update({name:name for name in ('ball','toy','brake','slide','stumble','climb')})
SOURCE_ACTION['fish']='fish'
SOURCE_ACTION['fly']='fly'
SOURCE_ACTION['turn']='turn'
SOURCE_ACTION['cursor-pounce']='cursor-pounce'
SOURCE_ACTION.update({'walk':'walk','run':'run','eat':'eat'})
SOURCE_ACTION['sleep']='sleep-entry'
SOURCE_ACTION['settle']='grounded-settle'
SOURCE_ACTION.update({'tail-chase':'tail-chase','roll':'roll'})
SOURCE_ACTION.update({name:name for name in IDLE_GESTURES+IDLE_GESTURES_V42})
IDENTITY_PATH=DIRECTORY/'identity-v29.json'
IDENTITY=json.loads(IDENTITY_PATH.read_text(encoding='utf-8')) if IDENTITY_PATH.exists() else {'clips':{}}
REACH_KEYS = {
    'cream': [(18, 300, 651, 369, 651), (36, 300, 651, 369, 651),
        (54, 243, 360, 378, 360), (72, 282, 228, 396, 306),
        (90, 228, 312, 360, 222), (108, 282, 249, 396, 330),
        (126, 252, 636, 348, 633), (141, 300, 651, 369, 651)],
    'tuxedo': [(18, 282, 693, 378, 693), (36, 282, 693, 378, 693),
        (54, 243, 366, 405, 303), (72, 282, 309, 402, 354),
        (90, 234, 357, 372, 309), (108, 285, 336, 408, 369),
        (126, 246, 660, 348, 678), (141, 282, 693, 378, 693)]}
BALL_KEYS = {
    'cream': [(24,326,713),(36,442,679),(48,487,575),(60,396,722),(72,461,710),(82,480,675)],
    'tuxedo': [(42,464,734),(54,498,731),(66,520,635),(78,559,676),(90,520,724),(100,520,724)]}


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def save_atlas(image, path):
    """Choose the smaller lossless PNG encoding without changing any pixels."""
    candidates=[]
    for optimize in (False,True):
        stream=BytesIO();image.save(stream,format='PNG',optimize=optimize)
        candidates.append(stream.getvalue())
    path.write_bytes(min(candidates,key=len))
    if PNG_OPTIMIZER:
        # Optional authoring compression only. Preserve every RGBA byte,
        # including transparent pixels, and the runtime's RGBA8 PNG format.
        before=hashlib.sha256(image.tobytes()).digest()
        subprocess.run([str(PNG_OPTIMIZER),'--nx','-o','3','--threads','2','--quiet',str(path)],check=True)
        encoded=path.read_bytes()
        with Image.open(path) as checked:
            if encoded[24:26]!=bytes([8,6]) or checked.mode!='RGBA' or hashlib.sha256(checked.tobytes()).digest()!=before:
                raise ValueError('Lossless optimizer changed registered pixels: '+str(path))


def write_json(path, value):
    path.write_text(json.dumps(value, ensure_ascii=False, indent=2) + '\n', encoding='utf-8', newline='\n')


def background_palette(rgb):
    border=np.concatenate((rgb[:4].reshape(-1,3),rgb[-4:].reshape(-1,3),
        rgb[:,:4].reshape(-1,3),rgb[:,-4:].reshape(-1,3))).astype(np.float32)
    red,green,blue=border.T
    known=(green>np.maximum(red,blue)*1.22+12)|(border.max(axis=1)<12)
    if known.mean()>.98:return None
    cv2.setRNGSeed(28)
    return cv2.kmeans(border[::4],12,None,(cv2.TERM_CRITERIA_EPS|cv2.TERM_CRITERIA_MAX_ITER,20,.5),1,cv2.KMEANS_PP_CENTERS)[2]


def foreground(rgb, palette=None, remove_ball=False, remove_wall=False, keep_feather=False, keep_fly=False, haze=False):
    values = rgb.astype(np.float32)
    red, green, blue = values.transpose(2, 0, 1)
    backdrop = green > np.maximum(red, blue) * 1.22 + 12
    if haze:
        # A generated sneeze may paint a pale breath over the backdrop. It
        # is white mixed into chroma green, so green still leads red and
        # blue; fur, skin and irises never do outside the antialiased rim.
        backdrop |= (green - np.maximum(red, blue) > 14) & (green > 120)
    border=np.concatenate((rgb[0],rgb[-1],rgb[:,0],rgb[:,-1]))
    if (border.max(axis=1)<12).mean()>.5:
        backdrop |= values.max(axis=2)<4
    if remove_wall:
        # The reference's full-height monitor rim is scenery, never a cat part.
        rim=(rgb[:12].max(axis=2)-rgb[:12].min(axis=2)<24)&(rgb[:12].mean(axis=2)>60)
        columns=np.where(rim.mean(axis=0)>.85)[0]
        columns=columns[columns>rgb.shape[1]*.65]
        if len(columns):backdrop[:,max(0,columns.min()-3):]=True
    if palette is not None:
        nearest=np.full(rgb.shape[:2],np.inf,np.float32)
        for color in palette:nearest=np.minimum(nearest,np.sum((values-color)**2,axis=2))
        candidate=(backdrop|(nearest<22**2)).astype(np.uint8)
        _,regions=cv2.connectedComponents(candidate,8)
        border_ids=np.unique(np.concatenate((regions[0],regions[-1],regions[:,0],regions[:,-1])))
        backdrop=np.isin(regions,border_ids[border_ids!=0])
    count, labels, stats, _ = cv2.connectedComponentsWithStats((~backdrop).astype(np.uint8), 8)
    if count < 2:
        raise ValueError('No character foreground')
    actor=1+np.argmax(stats[1:,cv2.CC_STAT_AREA])
    mask = (labels == actor).astype(np.uint8)
    if keep_fly:
        left,top,width,height,area=stats[actor]
        for component in range(1,count):
            x,y,w,h,size=stats[component]
            if component!=actor and 4<size<area*.035 and w<85 and h<65 and \
                    left-180<x+w and x<left+width+220 and top-140<y<top+height-40:
                mask[labels==component]=1
    if keep_feather:
        left,top,width,height,area=stats[actor]
        for component in range(1,count):
            x,y,w,h,size=stats[component]
            if component!=actor and 35<size<area*.15 and h<90 and w<240 and \
                    left-70<x+w and x<left+width+70 and top+height-90<y<top+height+40:
                mask[labels==component]=1
    if remove_ball:
        # Include the dark red rim. Removing just the bright hemisphere
        # leaves a crescent under the paw when the physics ball rolls away.
        red_ball=(red>180)&(green<90)&(blue<95)&(red>green*2)
        count,labels,stats,_=cv2.connectedComponentsWithStats(red_ball.astype(np.uint8),8)
        seeds=np.zeros(mask.shape,np.uint8)
        for component in range(1,count):
            if stats[component,cv2.CC_STAT_AREA]>350:
                seeds[labels==component]=1
        # Grow only the identified ball seed into its dark rim. A broad red
        # threshold by itself also selects ginger stripes and pink ear fur.
        dark_red=(red>35)&(red>green*1.5+12)&(red>blue*1.5+12)
        _,regions=cv2.connectedComponents(dark_red.astype(np.uint8),8)
        ids=np.unique(regions[seeds>0]);ids=ids[ids!=0]
        removal=np.isin(regions,ids).astype(np.uint8)
        mask[cv2.dilate(removal,np.ones((3,3),np.uint8))>0]=0
        count,labels,stats,_=cv2.connectedComponentsWithStats(mask,8)
        if count>1:mask=(labels==1+np.argmax(stats[1:,cv2.CC_STAT_AREA])).astype(np.uint8)
    # Preserve dark eyes, mouth and fur enclosed by the character outline.
    exterior = (1 - mask).copy()
    cv2.floodFill(exterior, None, (0, 0), 2)
    # The lifted hunting paw can enclose a real chroma-green gap. Retain
    # enclosed dark facial features, but never turn that green gap into fur.
    enclosed=exterior==1
    enclosed &= ~(green>np.maximum(red,blue)*1.22+12)
    mask[enclosed] = 1
    alpha = cv2.GaussianBlur(mask.astype(np.float32), (0, 0), .36)
    alpha[cv2.distanceTransform(mask, cv2.DIST_L2, 5) > 1.2] = 1
    alpha = np.rint(alpha.clip(0, 1) * 255).astype(np.uint8)
    alpha[alpha < 12] = 0
    # Remove green spill only on the antialiased outer edge.
    edge = (alpha > 0) & (alpha < 245)
    corrected = rgb.copy()
    corrected[:, :, 1][edge] = np.minimum(green, np.maximum(red, blue))[edge].astype(np.uint8)
    if haze:
        # The same breath also crosses the body for a drawing or two. No part
        # of either coat is greener than it is red or blue, so the tint can be
        # taken back out without touching fur, skin or eyes.
        tinted = (alpha > 0) & (green > np.maximum(red, blue))
        corrected[:, :, 1][tinted] = np.minimum(np.maximum(red, blue), (red + blue) / 2 + 8)[tinted].astype(np.uint8)
    corrected[alpha == 0] = 0
    return Image.fromarray(np.dstack((corrected, alpha)), 'RGBA')


def head_root(image):
    alpha = np.asarray(image.getchannel('A'))
    x0, y0, x1, y1 = image.getbbox()
    rows = alpha[y0:y0 + round((y1 - y0) * .56)] > 128
    yy, xx = np.where(rows)
    return float((xx.min() + xx.max()) / 2), float(y0), float(y1)


def eye_material(source, rect, clip):
    """Locate dark amber irises while excluding warm ear and forehead fur."""
    x, y, width, height = rect
    rgba = np.asarray(source.crop((x, y, x + width, y + height)))
    red, green, blue, alpha = rgba.transpose(2, 0, 1).astype(np.float32)
    yy, xx = np.mgrid[:height, :width]
    # Find the pupil/eye outline first. Orange forehead and tail stripes can
    # match iris hue, but cannot become an eye just because they are amber.
    candidate = (alpha > 180) & (np.maximum.reduce((red,green,blue))<90)
    rotated=clip in ('roll','tail-chase','brake','slide','stumble')
    candidate &= (yy > height * .05) & (yy < height * (.95 if rotated else .68))
    candidate &= xx > width * (.05 if rotated else .55 if clip in ('jump','ball','climb') else .12)
    hsv = np.asarray(Image.fromarray(rgba).convert('RGB').convert('HSV'))
    amber = (hsv[:, :, 0] >= 5) & (hsv[:, :, 0] <= 43) & (hsv[:, :, 1] > 110) & (hsv[:, :, 2] > 35) & (hsv[:, :, 2] < 225)
    count, labels, stats, centers = cv2.connectedComponentsWithStats(candidate.astype(np.uint8), 8)
    regions = []
    for index in range(1, count):
        left, top, w, h, area = stats[index]
        if area >= 24 and w >= 6 and h >= 8 and .4 < w / h < 1.8 and area / (w * h) > .3:
            region=((xx-(left+w/2))/(w/2+3))**2+((yy-(top+h/2))/(h/2+3))**2<=1
            if not rotated or np.count_nonzero(region&amber)>=3:regions.append((area, left, top, w, h))
    regions = sorted(sorted(regions, reverse=True)[:2], key=lambda region: region[1])
    mask = np.zeros((height, width), np.uint8)
    eyes = []
    for ordinal, (_, left, top, w, h) in enumerate(regions):
        region = ((xx - (left + w / 2)) / (w / 2 + 3)) ** 2 + ((yy - (top + h / 2)) / (h / 2 + 3)) ** 2 <= 1
        pigment = ordinal + 1
        if len(regions)==1 and rotated:
            # A left-facing profile exposes the blue anatomical left eye.
            # Locate the small pink nose next to the pupil, excluding ear/pad
            # regions; do not label every single visible eye gold.
            pink=(alpha>180)&(red>110)&(red>green+22)&(blue>=green-3)
            n,_,stats2,centers2=cv2.connectedComponentsWithStats(pink.astype(np.uint8),8)
            cx,cy=left+w/2,top+h/2
            noses=[tuple(centers2[i]) for i in range(1,n) if 2<=stats2[i,cv2.CC_STAT_AREA]<=32 and
                   1<=stats2[i,cv2.CC_STAT_WIDTH]<=9 and 1<=stats2[i,cv2.CC_STAT_HEIGHT]<=8 and
                   cy-2<=centers2[i][1]<=cy+25 and abs(centers2[i][0]-cx)<=26]
            if noses:
                nose=min(noses,key=lambda point:(point[0]-cx)**2+(point[1]-cy)**2)
                if nose[0]<cx:pigment=2
        mask[region & amber] = pigment
        eyes.append({'rect': [x + int(left), y + int(top), int(w), int(h)],
            'anatomical_side': 'right' if pigment==1 else 'left',
            'material': 'gold' if pigment==1 else 'blue', 'pixels': int(np.count_nonzero(region & amber))})
    return eyes, mask


class EyeIdentityTracker:
    """Keep anatomical eye IDs when a rolling head crosses the screen x axis."""
    def __init__(self):self.previous={};self.last_seen=-100
    def apply(self,eyes,mask,frame,index):
        if not eyes:return eyes,mask
        from itertools import permutations
        x,y,_,_=frame['rect'];ax,ay=frame['anchor']
        points=[(e['rect'][0]+e['rect'][2]/2-x-ax,e['rect'][1]+e['rect'][3]/2-y-ay) for e in eyes]
        ids=[1 if e['material']=='gold' else 2 for e in eyes]
        if self.previous and index-self.last_seen<=12:
            choices=list(permutations((1,2),len(eyes)))
            def cost(choice):
                return sum((points[i][0]-self.previous[label][0])**2+(points[i][1]-self.previous[label][1])**2
                           if label in self.previous else 1000 for i,label in enumerate(choice))
            ids=list(min(choices,key=cost))
        result=np.zeros_like(mask)
        for eye,point,label in zip(eyes,points,ids):
            old=1 if eye['material']=='gold' else 2;result[mask==old]=label
            eye['material']='gold' if label==1 else 'blue';eye['anatomical_side']='right' if label==1 else 'left'
            self.previous[label]=point
        self.last_seen=index
        return eyes,result


def jump_ear_weights(rgba, anchor_x, skin_weight):
    """Follow the two pinnae of the registered right-facing jump, even mid-blink."""
    red, green, blue, alpha = rgba.astype(np.float32).transpose(2, 0, 1)
    yy, xx = np.indices(alpha.shape)
    # Register each apex to its own opaque silhouette. The tail rises higher
    # than the near ear during landing, outside these two root-relative strips.
    # A peach-to-pink gradient spans many hues in the retained video.
    tint = np.clip(((red - green) - .9 * (green - blue) - 9) / 49, 0, 1)
    tint *= np.clip((red - 75) / 50, 0, 1)
    for left, right, dx, dy, rx, ry in (
            (-9, 12, 0, 13, 12, 16), (26, 47, 2, 12, 7, 14)):
        band = (alpha >= 165) & (xx >= anchor_x + left) & (xx <= anchor_x + right)
        if not band.any():
            raise ValueError('Missing ear silhouette in the registered jump')
        top = yy[band].min()
        tip_x = np.median(xx[band & (yy <= top + 1)])
        distance = np.sqrt(((xx - tip_x - dx) / rx) ** 2 + ((yy - top - dy) / ry) ** 2)
        # Keep the original wisps and soft shadow rather than thresholding
        # individual compressed pixels into either white fur or pink skin.
        blend = np.clip((1.55 - distance) / .45, 0, 1)
        skin_weight = skin_weight * (1 - blend) + tint * blend * np.clip((1.14 - distance) / .37, 0, 1)
    return skin_weight


def snow_material(source, eyes, props=None, strict_skin=False, jump_anchor_x=None, closed_eye_skin=False):
    rgba = np.asarray(source)
    rgb = rgba[:, :, :3].astype(np.float32)
    red, green, blue = rgb.transpose(2, 0, 1)
    luma = rgb @ np.array([.2126, .7152, .0722])
    value = np.interp(luma, [0, 25, 60, 120, 180, 255], [0, 20, 70, 210, 235, 255])
    # Remove orange coat pigment rather than turning it into dark grey tabby
    # stripes. Smooth material weights retain illumination and fine texture;
    # actual nose/ear/pad pigment is restored below.
    smooth=lambda v:np.clip(v,0,1)**2*(3-2*np.clip(v,0,1))
    fur=smooth((red-blue-12)/30)*smooth((red-green-4)/15)*smooth((red-80)/40)
    white=np.maximum(value,225+.07*(luma-140))
    value=value*(1-fur)+white*fur
    result = np.stack((value + 1, value, value - 1), axis=2).clip(0, 255)
    # Orange fur and pink skin overlap at low resolution. Require the pink
    # blue-channel component so forehead/tail fur cannot become pink islands.
    pink = (red > 100) & (red - green > 8) & (green - blue < 18) & (blue > red * .52)
    if strict_skin:
        # Skin has a strong red/green separation. Requiring blue>=green
        # erased the peach inner ears and pads along with orange fur.
        hsv_skin=np.asarray(source.convert('RGB').convert('HSV')).astype(float)
        hue=np.minimum(hsv_skin[:,:,0],256-hsv_skin[:,:,0])
        pink=(hue<18)&(hsv_skin[:,:,1]>40)&(red-green>42)
        if np.any(eyes):
            centers=[];widths=[]
            for label in (1,2):
                ey,ex=np.where(eyes==label)
                if len(ex):centers.append((float(ex.mean()),float(ey.mean())));widths.append(float(ex.max()-ex.min()+1))
            cx,cy=np.mean(centers,axis=0);cy-=7
            span=np.hypot(*(np.asarray(centers[0])-centers[-1])) if len(centers)==2 else max(widths)*1.5
            # Profile views foreshorten the distance between the eyes, not
            # the skull. Keep the canonical head envelope so inner ears do
            # not lose their skin pigment when only one eye is visible.
            rx,ry=max(38,span*1.15+4),max(46,span*1.4+4)
            yy,xx=np.indices(eyes.shape)
            head=((xx-cx)/rx)**2+((yy-cy)/ry)**2<=1
            # Peach tail stripes overlap ear pigment. Only the connected
            # head region or genuinely pink pads may retain that material.
            pink &= head|(blue>=green)
        if closed_eye_skin:
            # A yawn or sneeze closes both eyes, so no head envelope can be
            # placed, and a raised greeting tail crosses the envelope. Ear,
            # nose and tongue skin keeps more blue than the ginger tail and
            # ear-back stripes of the same hue; the open mouth is a far
            # deeper red than any fur.
            pink &= (blue>=green*.7)|((red>green*2)&(blue>=green*.5))|(red>green*2.6)
    weight = np.clip((red - green - 8) / 20, 0, 1) * np.clip((18 - (green - blue)) / 12, 0, 1) * pink
    if strict_skin:
        weight=np.clip((red-green-42)/10,0,1)*np.clip((18-hue)/4,0,1)*pink
    if closed_eye_skin and weight.any():
        # A lowered head shows a sliver of ginger shadow at each folded ear
        # tip. Left as skin on a white coat it reads as a speck of dirt; real
        # ears, blush, nose and tongue are larger or sit lower on the face.
        opaque=np.flatnonzero((rgba[:,:,3]>128).any(axis=1))
        limit=opaque[0]+.35*(opaque[-1]-opaque[0]+1) if len(opaque) else 0
        count,labels,stats,centers=cv2.connectedComponentsWithStats((weight>.2).astype(np.uint8),8)
        for component in range(1,count):
            if stats[component,cv2.CC_STAT_AREA]<30 and centers[component][1]<limit:
                weight[labels==component]=0
    if jump_anchor_x is not None:
        weight = jump_ear_weights(rgba, jump_anchor_x, weight)
    result = result * (1 - weight[:, :, None]) + rgb * weight[:, :, None]
    skin = (weight >= .999) & (eyes == 0)
    result[skin] = rgb[skin]
    hsv = np.asarray(source.convert('RGB').convert('HSV')).copy()
    for pigment, hue in ((1, 27), (2, 145)):
        selected = eyes == pigment
        hsv[:, :, 0][selected] = hue
        hsv[:, :, 1][selected] = np.minimum(180, hsv[:, :, 1][selected])
        hsv[:, :, 2][selected] = np.minimum(240, hsv[:, :, 2][selected].astype(float) * 1.12).astype(np.uint8)
    painted = np.asarray(Image.fromarray(hsv, 'HSV').convert('RGB'))
    result[eyes > 0] = painted[eyes > 0]
    if props is not None:result[props]=rgb[props]
    output = np.clip(np.dstack((result, rgba[:, :, 3])), 0, 255).astype(np.uint8)
    output[rgba[:, :, 3] == 0, :3] = 0
    return Image.fromarray(output, 'RGBA'), {'alpha_exact': np.array_equal(output[:, :, 3], rgba[:, :, 3]),
        'skin_rgb_exact': np.array_equal(output[:, :, :3][skin], rgba[:, :, :3][skin])}


def selection(clip):
    if clip in IDENTITY['clips']:return list(range(IDENTITY['clips'][clip]['frame_count']))
    if clip=='fly':return list(range(144))+list(range(170,192))
    extra={'ball':range(24,84,2),'toy':range(6,146,2),'brake':range(42,142,3),
        'slide':range(42,144,2),'stumble':range(45,150,2),'climb':range(0,158),'fish':range(0,158)}
    if clip in extra:return list(extra[clip])
    if clip == 'jump':
        return list(range(42, 104))
    if clip == 'groom':
        return list(range(12, 138))
    if clip == 'knead':
        return list(range(22, 142))
    if clip == 'reach':
        return list(range(18, 142, 3))
    return list(range(22, 142, 2))


def durations(clip, indices):
    if clip in IDENTITY['clips']:
        config=IDENTITY['clips'][clip]
        if 'exposures_ms' in config:return config['exposures_ms']
        clock=np.linspace(0,config['duration_ms'],len(indices)+1)
        return [int(round(clock[i+1])-round(clock[i])) for i in range(len(indices))]
    if clip=='fly':
        return [30 if 96<=index<144 else round((ordinal+1)*1000/24)-round(ordinal*1000/24)
            for ordinal,index in enumerate(indices)]
    if clip == 'jump':
        return [20 if index<81 else 40 for index in indices]
    total = {'groom':5250,'knead':5200,'reach':1550,'punch':2900,
        'ball':1050,'toy':3300,'brake':900,'slide':1600,'stumble':2600,'climb':6583,'fish':6583}[clip]
    if clip == 'punch':
        points = [(22, 0), (40, 700), (68, 1100), (102, 1700), (126, 2100), (140, 2600), (142, total)]
        clock = np.interp(indices + [142], *np.asarray(points).T)
    else:
        clock = np.linspace(0, total, len(indices) + 1)
    return [int(round(clock[i + 1]) - round(clock[i])) for i in range(len(indices))]


def bake(clip, character, indices):
    if clip in IDENTITY['clips']:indices=IDENTITY['clips'][clip]['source_indices'][character]
    elif clip=='ball' and character=='tuxedo':indices=[i+18 for i in indices]
    settings=IDENTITY.get('clips',{}).get(clip,{})
    selected_files=settings.get('source_files',{}).get(character)
    default_source='sources/'+f'{character}-{SOURCE_ACTION[clip]}.mp4'
    selected_files=selected_files or [default_source]*len(indices)
    if len(selected_files)!=len(indices):raise ValueError('Source file/frame registration mismatch')
    decoded={};source_records=[]
    for filename in dict.fromkeys(selected_files):
        source=DIRECTORY/filename
        video=cv2.VideoCapture(str(source))
        if not video.isOpened():raise ValueError('Cannot decode '+str(source))
        source_frames=[]
        while True:
            valid,bgr=video.read()
            if not valid:break
            source_frames.append(cv2.cvtColor(bgr,cv2.COLOR_BGR2RGB))
        fps=video.get(cv2.CAP_PROP_FPS);video.release()
        if abs(fps-24)>.01:raise ValueError('Unexpected source cadence')
        decoded[filename]=source_frames
        source_records.append({'path':filename,'sha256':sha(source),'frame_count':len(source_frames),'fps':fps})
    path=DIRECTORY/selected_files[0];frames=decoded[selected_files[0]]
    chosen=[decoded[filename][index] for filename,index in zip(selected_files,indices)]
    if max(indices) >= len(frames) or abs(fps - 24) > .01:
        raise ValueError('Unexpected original video cadence or duration')
    palette=None if clip=='climb' else background_palette(frames[0])
    neutral = foreground(frames[0],palette,clip=='ball',clip=='climb',clip in ('toy','fish','eat'))
    center, top, bottom = head_root(neutral)
    factor = REFERENCE_HEIGHT / (bottom - top)
    if IDENTITY.get('canonical_reference_height') and clip in IDENTITY['clips']:
        # All templates retain the original pixel scale. A four-legged pose
        # must not be enlarged just because it is shorter than a seated pose.
        factor=REFERENCE_HEIGHT/(IDENTITY['canonical_reference_height']*frames[0].shape[0]/1024)
    columns = 8
    rows = (len(indices) + columns - 1) // columns
    atlas = Image.new('RGBA', (columns * CELL, rows * CELL))
    records = []
    paws = []
    props=[];prop_visible=[];source_roots=[]
    for ordinal, source_index in enumerate(indices):
        original=chosen[ordinal]
        local_palette=background_palette(original) if clip=='stumble' and character=='cream' else palette
        image = foreground(original,local_palette,clip=='ball',clip=='climb',clip in ('toy','fish','eat'),clip=='fly',
            haze=bool(settings.get('haze_key')))
        anchor_x, anchor_y = center, float(image.getbbox()[3])
        source_registration=settings.get('source_registration',{}).get(selected_files[ordinal],{})
        ground_root=source_registration.get('fixed_ground_root',settings.get('fixed_ground_root',{}).get(character))
        if ground_root is not None:
            # Gallop suspension is part of the original pose. Registering
            # every airborne toe to the floor would erase the small flight.
            anchor_y=float(ground_root) if settings.get('ground_root_mode')=='fixed' else max(anchor_y,ground_root)
        if clip in ('ball','brake','slide','stumble','climb'):
            anchor_x,_,_=head_root(image)
        horizontal_root=source_registration.get('fixed_horizontal_root',settings.get('fixed_horizontal_root',{}).get(character))
        if horizontal_root is not None:
            anchor_x=horizontal_root
        elif clip in ('walk','run'):
            alpha=np.asarray(image.getchannel('A'));x0,y0,x1,y1=image.getbbox()
            yy,xx=np.where((alpha>180)&(np.indices(alpha.shape)[0]>y0+(y1-y0)*.60)&
                (np.indices(alpha.shape)[0]<y0+(y1-y0)*.84))
            if len(xx):anchor_x=float(np.median(xx))
        if clip=='climb':
            anchor_x=image.getbbox()[2]-48*REFERENCE_HEIGHT/110/factor
        if clip=='toy':
            rgba=np.asarray(image);red,green,blue,alpha=rgba.transpose(2,0,1).astype(float)
            yy,xx=np.mgrid[:image.height,:image.width]
            brown=(alpha>180)&(red>50)&(red<205)&(red>green*1.08)&(green>blue*1.08)&(yy>anchor_y-75)
            count,labels,stats,centers=cv2.connectedComponentsWithStats(brown.astype(np.uint8),8)
            candidates=[i for i in range(1,count) if 5<stats[i,cv2.CC_STAT_AREA]<10000]
            if candidates:
                picked=max(candidates,key=lambda i:stats[i,cv2.CC_STAT_AREA]);px,py=centers[picked]
            else:px,py=anchor_x,anchor_y-8
            props.append([(px-anchor_x)*factor*110/REFERENCE_HEIGHT,(anchor_y-py)*factor*110/REFERENCE_HEIGHT])
            prop_visible.append(bool(candidates))
        if settings.get('root_keys'):
            keys=np.asarray(settings['root_keys'][character],dtype=float)
            anchor_x=float(np.interp(source_index,keys[:,0],keys[:,1]))
            anchor_y=float(np.interp(source_index,keys[:,0],keys[:,2]))
        elif clip == 'jump' and (settings.get('intro_frames',18)<=ordinal<settings.get('landing_frame',39)
                                 if clip in IDENTITY['clips'] else 60<=source_index<=80):
            moving_x, _, _ = head_root(image)
            anchor_x += moving_x - center
        source_roots.append([anchor_x,anchor_y])
        image = image.resize((round(image.width * factor), round(image.height * factor)), Image.Resampling.LANCZOS)
        if image.mode=='RGBA':
            rgba=np.array(image)
            # Downsampling can mix yellow fur with cyan antialias pixels.
            # Despill that low-alpha fringe after the final sampling pass.
            green=rgba[:,:,1].astype(float);other=np.maximum(rgba[:,:,0],rgba[:,:,2])
            fringe=(rgba[:,:,3]>0)&(green>other*1.1+5)
            rgba[:,:,1][fringe]=other[fringe]
            if settings.get('edge_despill_px'):
                distance=cv2.distanceTransform((rgba[:,:,3]>180).astype(np.uint8),cv2.DIST_L2,5)
                edge=(rgba[:,:,3]>0)&(distance<=settings['edge_despill_px'])&(green>other+2)
                rgba[:,:,1][edge]=other[edge]
            image=Image.fromarray(rgba,'RGBA')
        shift = (round(ROOT_POINT[0] - anchor_x * factor), round(ROOT_POINT[1] - anchor_y * factor))
        bounds = image.getbbox()
        if bounds[0] + shift[0] < 0 or bounds[1] + shift[1] < 0 or bounds[2] + shift[0] > CELL or bounds[3] + shift[1] > CELL:
            raise ValueError(f'Clipped {character} {clip} frame {source_index}: {bounds}, {shift}')
        cell = Image.new('RGBA', (CELL, CELL))
        cell.paste(image, shift)
        x, y = ordinal % columns * CELL, ordinal // columns * CELL
        atlas.paste(cell, (x, y))
        records.append({'rect': [x, y, CELL, CELL], 'anchor': list(ROOT_POINT)})
        if clip == 'reach' and clip in IDENTITY['clips'] and not settings.get('paw_keys'):
            rgba=np.asarray(image);red,green,blue,alpha=rgba.transpose(2,0,1).astype(float)
            yy,xx=np.mgrid[:image.height,:image.width]
            # The recorded pink paw pads, excluding ears and the central nose.
            px=(ROOT_POINT[0]-shift[0]);py=(ROOT_POINT[1]-shift[1])
            pink=(alpha>180)&(red>110)&(red>green+22)&(blue>green*.9)&(yy>py-90)&(yy<py-5)
            points=[]
            for sign in (-1,1):
                region=pink&((xx-px)*sign>8)&((xx-px)*sign<45)
                count,labels,stats,centers=cv2.connectedComponentsWithStats(region.astype(np.uint8),8)
                found=[i for i in range(1,count) if stats[i,cv2.CC_STAT_AREA]>=3]
                point=centers[max(found,key=lambda i:stats[i,cv2.CC_STAT_AREA])] if found else (px+sign*24*factor,py-8*factor)
                points.append([(point[0]+shift[0]-ROOT_POINT[0])*110/REFERENCE_HEIGHT,
                    (ROOT_POINT[1]-point[1]-shift[1])*110/REFERENCE_HEIGHT])
            paws.append(points)
        elif clip in ('reach','punch','cursor-pounce') and settings.get('paw_keys'):
            keys=np.asarray(settings['paw_keys'][character])
            coordinates=[np.interp(source_index,keys[:,0],keys[:,i]) for i in range(1,5)]
            alpha=np.asarray(cell.getchannel('A'));yy,xx=np.where(alpha>180)
            pair=[]
            for i in (0,2):
                px=ROOT_POINT[0]+(coordinates[i]-anchor_x)*factor
                py=ROOT_POINT[1]+(coordinates[i+1]-anchor_y)*factor
                # Interpolated annotations follow the toe. Constrain the
                # sample to visible source fur, including the fast downswing,
                # so a contact point can never float outside the drawing.
                best=np.argmin((xx-px)**2+(yy-py)**2)
                px,py=float(xx[best]),float(yy[best])
                pair.append([(px-ROOT_POINT[0])*110/REFERENCE_HEIGHT,(ROOT_POINT[1]-py)*110/REFERENCE_HEIGHT])
            paws.append(pair)
        elif clip == 'reach':
            keys = np.asarray(REACH_KEYS[character])
            coordinates = [np.interp(source_index, keys[:, 0], keys[:, component]) for component in range(1, 5)]
            paws.append([[(coordinates[i] - anchor_x) * factor * 110 / REFERENCE_HEIGHT,
                (anchor_y - coordinates[i + 1]) * factor * 110 / REFERENCE_HEIGHT] for i in (0, 2)])
        if clip=='ball' and settings.get('paw_keys'):
            keys=np.asarray(settings['paw_keys'][character]);px,py=[np.interp(source_index,keys[:,0],keys[:,i]) for i in (3,4)]
            rgba=np.asarray(cell);yy,xx=np.where(rgba[:,:,3]>180)
            tx=ROOT_POINT[0]+(px-anchor_x)*factor;ty=ROOT_POINT[1]+(py-anchor_y)*factor
            best=np.argmin((xx-tx)**2+(yy-ty)**2)
            point=[(float(xx[best])-ROOT_POINT[0])*110/REFERENCE_HEIGHT,(ROOT_POINT[1]-float(yy[best]))*110/REFERENCE_HEIGHT]
            paws.append([point,point])
        elif clip=='ball' and clip in IDENTITY['clips']:
            # Nearest opaque toe to the video's red ball, restricted to the
            # planted forepaw band so a low nose cannot become a paw contact.
            raw=frames[source_index];r,g,b=raw.transpose(2,0,1).astype(float)
            red_ball=(r>180)&(g<90)&(b<95)
            yy,xx=np.where(red_ball)
            bx=float(np.median(xx)) if len(xx) else anchor_x+100
            by=float(np.median(yy)) if len(yy) else anchor_y-15
            actor=np.asarray(foreground(raw,local_palette,True));yy,xx=np.where((actor[:,:,3]>180)&(np.indices(raw.shape[:2])[0]>anchor_y-32))
            best=np.argmin((xx-bx)**2+(yy-by)**2);px,py=float(xx[best]),float(yy[best])
            point=[(px-anchor_x)*factor*110/REFERENCE_HEIGHT,(anchor_y-py)*factor*110/REFERENCE_HEIGHT]
            paws.append([point,point])
        elif clip=='ball':
            keys=np.asarray(BALL_KEYS[character]);px,py=[np.interp(source_index,keys[:,0],keys[:,i]) for i in (1,2)]
            point=[(px-anchor_x)*factor*110/REFERENCE_HEIGHT,(anchor_y-py)*factor*110/REFERENCE_HEIGHT]
            paws.append([point,point])
    if props and any(prop_visible):
        known=np.flatnonzero(prop_visible)
        for i,visible in enumerate(prop_visible):
            if not visible:props[i]=[float(np.interp(i,known,[props[j][axis] for j in known])) for axis in (0,1)]
    output = DIRECTORY / f'{character}-{clip}.png'
    save_atlas(atlas,output)
    return output, records, columns, rows, {'source': path.relative_to(DIRECTORY).as_posix(),
        'sha256': sha(path), 'source_fps': fps, 'source_frame_count': len(frames),
        'selected_frame_indices': indices, 'scale': factor, 'neutral_root': [center, bottom],
        'selected_source_files':selected_files,'source_files':source_records,
        'source_roots':source_roots,'ground_registration':
        'fixed_recorded_cat_floor' if settings.get('ground_root_mode')=='fixed' else
        'source_floor_with_penetration_guard' if settings.get('fixed_ground_root') else 'painted_sole',
        **({
            'fixed_horizontal_root':settings['fixed_horizontal_root'][character],
            } if settings.get('fixed_horizontal_root') else {}),
        'reference_height': REFERENCE_HEIGHT, 'paw_points_logical': paws,'prop_points_logical':props,'prop_visible':prop_visible,
        **({'source_contact_frames':[96,112,124,136] if character=='cream' else [104,116,128,140],
            'edited_source_ranges':[[0,191]],'attack_exposure_ms':'original_24_fps'} if clip=='fly' else {})}


def main(only=None,materials_only=False,metadata_only=False):
    for reference in IDENTITY.get('master_sources',[]):
        if sha(ROOT/reference['path'])!=reference['sha256']:raise ValueError('Master character design changed')
    for reference in IDENTITY.get('references',[]):
        if sha(DIRECTORY/reference['path'])!=reference['sha256']:raise ValueError('Canonical identity reference changed')
    selected={} if metadata_only else {clip:resource for clip,resource in RESOURCE.items() if not only or clip in only}
    old_entries={entry['clip']:entry for entry in json.loads((DIRECTORY/'manifest.json').read_text(encoding='utf-8'))['clips']}
    entries = [entry for entry in json.loads((DIRECTORY/'manifest.json').read_text(encoding='utf-8'))['clips']
        if entry['clip'] not in selected] if only or metadata_only else []
    evidence = json.loads((DIRECTORY/'registration.json').read_text(encoding='utf-8')) if only or materials_only or metadata_only else {}
    styles_path = ROOT / 'assets/styled-sprites/manifest.json'
    styles = json.loads(styles_path.read_text(encoding='utf-8'))
    style_order={(e['character'],e['base_resource_id']):i for i,e in enumerate(styles['atlases'])}
    replaced = set(selected.values())
    styles['atlases'] = [entry for entry in styles['atlases'] if entry['base_resource_id'] not in replaced]
    odd_policy_path = ROOT / 'assets/styled-sprites/odd-eye-policy.json'
    odd_policy = json.loads(odd_policy_path.read_text(encoding='utf-8'))
    policy_order={e['base_resource_id']:i for i,e in enumerate(odd_policy['atlases'])}
    odd_policy['atlases'] = [entry for entry in odd_policy['atlases'] if entry['base_resource_id'] not in replaced]
    iris_path = ROOT / 'assets/styled-sprites/odd-eye-iris-regions.json'
    iris = json.loads(iris_path.read_text(encoding='utf-8'))
    iris_order={e['base_resource_id']:i for i,e in enumerate(iris['atlases'])}
    iris['atlases'] = [entry for entry in iris['atlases'] if entry['base_resource_id'] not in replaced]
    for clip, resource in selected.items():
        indices = selection(clip)
        exposure = durations(clip, indices)
        steps = [{'frame': index, 'ms': milliseconds} for index, milliseconds in enumerate(exposure)]
        events = []
        if clip == 'walk' and clip in IDENTITY['clips']:
            layout=IDENTITY['clips'][clip];loop=layout.get('loop_frames',20);intro=layout.get('intro_frames',28)
            sequence={'intro':steps[loop:loop+intro],'loop':steps[:loop],'outro':steps[loop+intro:],
                'finish':'hold','duration_ms':0,'events':[]}
        elif clip == 'run' and clip in IDENTITY['clips']:
            layout=IDENTITY['clips'][clip];loop=layout.get('loop_frames',len(steps));intro=layout.get('intro_frames',0)
            sequence={'intro':steps[loop:loop+intro],'loop':steps[:loop],'outro':steps[loop+intro:],'finish':'hold','duration_ms':0,'events':[]}
        elif clip=='sleep' and clip in IDENTITY['clips']:
            intro=IDENTITY['clips'][clip]['intro_frames']
            sequence={'intro':steps[:intro],'loop':[steps[intro-1]],'outro':steps[intro:],
                'finish':'hold','duration_ms':0,'events':[]}
        elif clip=='loaf':
            # The settled drawings breathe forward and back, so a rest of any
            # length never repeats a jump between its last and first drawing.
            layout=IDENTITY['clips'][clip];intro=layout['intro_frames'];loop=layout['loop_frames']
            settled=steps[intro:intro+loop]
            sequence={'intro':steps[:intro],'loop':settled+settled[-2:0:-1],'outro':steps[intro+loop:],
                'finish':'complete','duration_ms':0,'events':[]}
        elif clip=='idle-breathe':
            # Resting breath repeats for as long as the cat stays idle. The film
            # starts and ends on the canonical seated reference, so the whole
            # take is one seamless loop.
            sequence={'intro':[],'loop':steps,'outro':[],'finish':'hold','duration_ms':0,'events':[]}
        elif clip in ('jump','cursor-pounce'):
            intro = IDENTITY['clips'][clip].get('intro_frames',18) if clip in IDENTITY['clips'] else indices.index(60)
            landing = IDENTITY['clips'][clip].get('landing_frame',39) if clip in IDENTITY['clips'] else indices.index(81)
            sequence = {'intro': steps[:intro], 'loop': steps[intro:landing], 'outro': steps[landing:],
                'finish': 'complete', 'duration_ms': 0, 'events': []}
        else:
            if clip == 'punch':
                contacts=IDENTITY['clips'][clip]['contact_steps'] if clip in IDENTITY['clips'] else [indices.index(index) for index in (40,102)]
                events = [{'step':index,'offset_ms':0,'type':'contact'} for index in contacts]
            if clip == 'fly':
                events = [{'step':indices.index(index),'offset_ms':0,'type':'contact'} for index in (96,112,124,136)]
            sequence = {'intro': steps, 'loop': [], 'outro': [], 'finish': 'complete', 'duration_ms': 0, 'events': events}
        if materials_only:
            old=old_entries[clip];cream=DIRECTORY/old['source']
            records=json.loads(json.dumps(old['frames']));columns,rows=old['columns'],old['rows']
            registration=evidence['cream-'+clip]
        else:
            cream, records, columns, rows, registration = bake(clip, 'cream', indices)
        evidence['cream-' + clip] = registration
        entries.append({'clip': clip, 'character': 0, 'source': cream.name, 'columns': columns, 'rows': rows,
            'reference_height': REFERENCE_HEIGHT, 'frames': records, 'frame_count': len(records),
            'sha256': sha(cream), 'sequence': sequence,
            **({'stride_pixels':IDENTITY['clips'].get(clip,{}).get('stride_pixels',40 if clip=='walk' else 82),'standing_frame':0,
                'movement_delay_ms':sum(step['ms'] for step in sequence['intro']) if clip=='walk' else 0} if clip in ('walk','run') else {})})
        if materials_only:
            tuxedo=DIRECTORY/f'tuxedo-{clip}.png';registration=evidence['tuxedo-'+clip]
        else:
            tuxedo, _, _, _, registration = bake(clip, 'tuxedo', indices)
        evidence['tuxedo-' + clip] = registration
        # Share one rectangle per pose while retaining both complete coats.
        # Tight source rectangles save decoded memory without fitting the
        # characters to independent bounding boxes or changing their scale.
        with Image.open(cream) as base, Image.open(tuxedo) as styled:
            for ordinal, record in enumerate(records):
                if materials_only:continue
                x, y, _, _ = record['rect']
                boxes = [image.crop((x, y, x + CELL, y + CELL)).getbbox() for image in (base, styled)]
                left = max(0, min(box[0] for box in boxes) - 2)
                top = max(0, min(box[1] for box in boxes) - 2)
                right = min(CELL, max(max(box[2] for box in boxes) + 2, ROOT_POINT[0] + 1))
                bottom = min(CELL, max(max(box[3] for box in boxes) + 2, ROOT_POINT[1] + 1))
                left, top = min(left, ROOT_POINT[0]), min(top, ROOT_POINT[1])
                record['rect'] = [x + left, y + top, right - left, bottom - top]
                record['anchor'] = [ROOT_POINT[0] - left, ROOT_POINT[1] - top]
        style_output = ROOT / 'assets/styled-sprites' / f'c8-r{resource}.png'
        style_output.write_bytes(tuxedo.read_bytes())
        styles['atlases'].append({'character': 8, 'base_resource_id': resource, 'resource_id': 700 + resource,
            'source': style_output.name, 'anchors': [record['anchor'] for record in records],
            'reference_height': REFERENCE_HEIGHT})
        with Image.open(cream) as source:
            snow = Image.new('RGBA', source.size)
            mask = Image.new('L', source.size)
            annotations = []
            tracker=EyeIdentityTracker()
            for index, record in enumerate(records):
                x, y, width, height = record['rect']
                eyes, local_mask = eye_material(source, record['rect'], clip)
                if clip in ('roll','stumble'):eyes,local_mask=tracker.apply(eyes,local_mask,record,index)
                local = source.crop((x, y, x + width, y + height))
                # Fur material must not recolor the feather, food or plate.
                # Registered prop regions stay below the muzzle and outside
                # the planted front-paw band of the canonical source.
                yy,xx=np.mgrid[:height,:width];ax,ay=record['anchor']
                props=None
                if clip=='toy':
                    point=evidence['cream-'+clip]['prop_points_logical'][index]
                    px=ax+point[0]*REFERENCE_HEIGHT/110;py=ay-point[1]*REFERENCE_HEIGHT/110
                    rgb=np.asarray(local)[:,:,:3].astype(float)
                    pigment=(rgb.max(axis=2)<235)&((rgb.max(axis=2)-rgb.min(axis=2)>22)|(rgb.max(axis=2)<65))
                    props=(((xx-px)/27)**2+((yy-py)/7)**2<1)&pigment&(xx>ax-5)&(yy>ay-11)
                elif clip=='fish':
                    rgb=np.asarray(local)[:,:,:3].astype(float)
                    props=(xx>ax+20)&(yy>ay-16)&(rgb[:,:,2]>rgb[:,:,1]*.95)
                elif clip=='eat':
                    rgb=np.asarray(local)[:,:,:3].astype(float)
                    metal=(rgb.max(axis=2)-rgb.min(axis=2)<18)&(rgb.max(axis=2)>65)&(rgb.max(axis=2)<220)
                    region=(xx>ax-43)&(xx<ax-2)&(yy>ay-14)
                    food=(xx>ax-35)&(xx<ax-15)&(yy<ay-4)&(rgb[:,:,0]>rgb[:,:,1]*1.35)&(rgb[:,:,0]>rgb[:,:,2]*1.35)
                    props=region&(metal|food) if np.count_nonzero(region&metal)>30 else None
                painted, checks = snow_material(local, local_mask, props,
                    bool(IDENTITY['clips'].get(clip,{}).get('strict_pink_skin')),
                    jump_anchor_x=record['anchor'][0] if clip == 'jump' else None,
                    closed_eye_skin=bool(IDENTITY['clips'].get(clip,{}).get('closed_eye_skin_guard')))
                if not checks['alpha_exact'] or not checks['skin_rgb_exact']:
                    raise ValueError(f'OddEye {clip} frame {index} changed geometry or skin: {checks}')
                snow.paste(painted, (x, y))
                mask.paste(Image.fromarray(local_mask), (x, y))
                annotations.append({'frame': index, 'eyes': eyes})
            snow_path = ROOT / 'assets/styled-sprites' / f'c10-r{resource}.png'
            mask_path = snow_path.parent / 'odd-eye-masks' / snow_path.name
            save_atlas(snow,snow_path)
            mask.save(mask_path)
            styles['atlases'].append({'character': 10, 'base_resource_id': resource,
                'resource_id': 900 + resource, 'source': snow_path.name})
            odd_policy['atlases'].append({'base_resource_id': resource,
                'base_source': cream.relative_to(ROOT).as_posix(), 'source': snow_path.name,
                'input_sha256': sha(cream), 'output_sha256': sha(snow_path),
                'source_alpha_sha256': hashlib.sha256(source.getchannel('A').tobytes()).hexdigest(),
                'iris_mask': 'odd-eye-masks/' + snow_path.name, 'iris_mask_sha256': sha(mask_path),
                'alpha_exact': True, 'skin_rgb_exact': True})
            iris['atlases'].append({'base_resource_id': resource, 'source': snow_path.name, 'frames': annotations})
    order=list(old_entries)+[clip for clip in RESOURCE if clip not in old_entries]
    entries.sort(key=lambda e:order.index(e['clip']))
    styles['atlases'].sort(key=lambda e:style_order.get((e['character'],e['base_resource_id']),100000))
    odd_policy['atlases'].sort(key=lambda e:policy_order.get(e['base_resource_id'],100000))
    iris['atlases'].sort(key=lambda e:iris_order.get(e['base_resource_id'],100000))
    manifest = DIRECTORY / 'manifest.json'
    write_json(manifest, {'schema': 2, 'clips': entries})
    write_json(styles_path, styles)
    odd_policy['additional_authoring_tool'] = 'tools/pack_video_actions.py'
    odd_policy['additional_authoring_tool_sha256'] = sha(Path(__file__))
    write_json(odd_policy_path, odd_policy)
    write_json(iris_path, iris)
    write_json(DIRECTORY / 'registration.json', evidence)
    header = ['// Generated by tools/pack_video_actions.py from annotated source-video paws.',
        '#pragma once', '#include "cat_deformation.hpp"', '#include "cat_sprite_sequence.hpp"', '#include <array>',
        'namespace cat::video_actions {', 'using Paws = std::array<cat::deform::Point,2>;']
    for action in ('reach','ball','punch','cursor-pounce'):
        symbol=action.title().replace('-','')
        for character in ('cream', 'tuxedo'):
            points = evidence[character + '-'+action]['paw_points_logical']
            header.append(f'inline constexpr std::array<Paws,{len(points)}> k{character.title()}{symbol}{{{{')
            for pair in points:
                header.append('    Paws{{' + ','.join('cat::deform::Point{' + ','.join(f'{value:.5f}' for value in point) + '}' for point in pair) + '}},')
            header.append('}};')
        header.extend([f'inline Paws {symbol}Paws(unsigned character,unsigned frame) {{',
            f'    const auto& points=character==8?kTuxedo{symbol}:kCream{symbol};',
            '    return points[std::min<unsigned>(frame,points.size()-1)];', '}'])
    ball=IDENTITY['clips']['ball']
    header.extend(['inline unsigned BallStandOffFrame(unsigned character) {',
        f'    return character==8?{ball["stand_off_frame"]["tuxedo"]}:{ball["stand_off_frame"]["cream"]};','}',
        'inline unsigned BallContactStartMs(unsigned character) {',
        f'    return character==8?{sum(ball["exposures_ms"][:ball["contact_windows"]["tuxedo"][0][0]])}:{sum(ball["exposures_ms"][:ball["contact_windows"]["cream"][0][0]])};','}',
        'inline unsigned BallContactEndMs(unsigned character) {',
        f'    return character==8?{sum(ball["exposures_ms"][:ball["contact_windows"]["tuxedo"][0][1]+1])}:{sum(ball["exposures_ms"][:ball["contact_windows"]["cream"][0][1]+1])};','}'])
    reach=IDENTITY['clips']['reach']
    starts={c:sum(reach['exposures_ms'][:reach['settle_start_frame'][c]]) for c in ('cream','tuxedo')}
    header.extend(['inline unsigned ReachSettleStart(unsigned character) {',
        f'    return character==8?{starts["tuxedo"]}:{starts["cream"]};','}',
        'inline unsigned ReachSettleDuration(unsigned character) {',
        f'    return {sum(reach["exposures_ms"])}-ReachSettleStart(character);','}',
        'inline unsigned ReachContact(unsigned character,unsigned frame) {'])
    for c,n in (('tuxedo',8),('cream',0)):
        prefix='if(character==8)' if n else 'else'
        header.append(f'    {prefix} {{')
        for index,(first,last) in enumerate(reach['contact_windows'][c],1):
            header.append(f'        if(frame>={first}&&frame<={last})return {index};')
        header.append('    }')
    header.extend(['    return 0;','}'])
    punch=IDENTITY['clips']['punch'];turn=IDENTITY['clips']['turn'];run=IDENTITY['clips']['run']
    header.append('inline unsigned PunchContact(unsigned character,unsigned frame) {')
    for c in ('tuxedo','cream'):
        header.append('    '+('if(character==8)' if c=='tuxedo' else 'else')+' {')
        for n,(a,b) in enumerate(punch['contact_windows'][c],1):header.append(f'        if(frame>={a}&&frame<={b})return {n};')
        header.append('    }')
    header.extend(['    return 0;','}', 'inline unsigned PunchFirstContactFrame(unsigned character) {',
        f'    return character==8?{punch["contact_windows"]["tuxedo"][0][0]+1}:{punch["contact_windows"]["cream"][0][0]+1};','}',
        'inline unsigned PunchContactCount(unsigned character) {',
        f'    return character==8?{len(punch["contact_windows"]["tuxedo"])}:{len(punch["contact_windows"]["cream"])};','}',
        'inline std::array<std::uint64_t,7> PunchExitMs(unsigned character) {'])
    exit_ms={c:[sum(punch['exposures_ms'][:f+1]) for f in punch['safe_exit_frames'][c]] for c in ('cream','tuxedo')}
    for c in exit_ms:exit_ms[c]+=[0]*(7-len(exit_ms[c]))
    header.extend(['    return character==8?std::array<std::uint64_t,7>{{'+','.join(map(str,exit_ms['tuxedo']))+'}}:std::array<std::uint64_t,7>{{'+','.join(map(str,exit_ms['cream']))+'}};','}',
        'inline std::array<unsigned,3> TurnTiming(unsigned character) {'])
    timing={}
    for c in ('cream','tuxedo'):
        a,b,_=turn['phase_steps'][c];e=turn['exposures_ms'];timing[c]=[sum(e[:a]),sum(e[a:a+b]),sum(e[a+b:])]
    header.extend(['    return character==8?std::array<unsigned,3>{{'+','.join(map(str,timing['tuxedo']))+'}}:std::array<unsigned,3>{{'+','.join(map(str,timing['cream']))+'}};','}'])
    if run.get('distance_knots'):
        for character in ('cream','tuxedo'):
            knots=run['distance_knots'][character]
            if len(knots)!=run['loop_frames']+1 or knots[0]!=0 or knots[-1]!=1 or any(a>=b for a,b in zip(knots,knots[1:])):
                raise ValueError('Run source distance clock must preserve every ordered source drawing')
            header.append(f'inline constexpr std::array<double,{len(knots)}> k{character.title()}RunDistance{{{{'+','.join(f'{x:.12f}' for x in knots)+'}};')
        header.extend(['inline double RunSourcePhase(unsigned character,double distancePhase) {',
            '    if(!std::isfinite(distancePhase))return 0;',
            '    const double phase=distancePhase-std::floor(distancePhase);',
            '    const auto& knots=character==8?kTuxedoRunDistance:kCreamRunDistance;',
            '    const auto next=std::upper_bound(knots.begin(),knots.end(),phase);',
            '    const auto index=std::min<std::size_t>(knots.size()-2,static_cast<std::size_t>(next-knots.begin()-1));',
            '    return (index+(phase-knots[index])/(knots[index+1]-knots[index]))/(knots.size()-1);','}'])
    else:header.extend(['inline double RunSourcePhase(unsigned,double phase) {return phase;}'])
    for symbol,config,key in (('TurnArrivalPhase',turn,'arrival_phase'),('GaitArrivalPhase',run,'transition_arrival')):
        header.extend([f'inline double {symbol}(unsigned character,bool running) {{',
            f'    if(character==8)return running?{config[key]["tuxedo"]["run"]:.8f}:{config[key]["tuxedo"]["walk"]:.8f};',
            f'    return running?{config[key]["cream"]["run"]:.8f}:{config[key]["cream"]["walk"]:.8f};','}'])
    boundary=IDENTITY['clips']['walk']['boundary_arrival']
    header.extend(['inline double WalkBoundaryPhase(unsigned character,bool reverseExit=false) {',
        f'    if(character==8)return reverseExit?{boundary["tuxedo"]["reverse_exit"]:.8f}:{boundary["tuxedo"]["entry"]:.8f};',
        f'    return reverseExit?{boundary["cream"]["reverse_exit"]:.8f}:{boundary["cream"]["entry"]:.8f};','}'])
    for action in ('walk','run','eat','turn'):
        for character in ('cream','tuxedo'):
            indices=evidence[character+'-'+action]['selected_frame_indices']
            header.append(f'inline constexpr std::array<unsigned,{len(indices)}> k{character.title()}{action.title()}Source{{{{'+','.join(map(str,indices))+'}};')
        header.extend([f'inline unsigned {action.title()}SourceFrame(unsigned character,unsigned frame) {{',
            f'    const auto& frames=character==8?kTuxedo{action.title()}Source:kCream{action.title()}Source;',
            '    return frames[std::min<unsigned>(frame,frames.size()-1)];','}'])
        if action=='walk' and IDENTITY['clips'][action].get('source_files'):
            for character in ('cream','tuxedo'):
                files=IDENTITY['clips'][action]['source_files'][character]
                header.append(f'inline constexpr std::array<const char*,{len(files)}> k{character.title()}WalkFiles{{{{'+','.join(json.dumps(p) for p in files)+'}};')
            header.extend(['inline const char* WalkSourceFile(unsigned character,unsigned frame) {',
                '    const auto& files=character==8?kTuxedoWalkFiles:kCreamWalkFiles;',
                '    return files[std::min<unsigned>(frame,files.size()-1)];','}'])
    for character in ('cream','tuxedo'):
        points=evidence[character+'-toy']['prop_points_logical']
        header.append(f'inline constexpr std::array<cat::deform::Point,{len(points)}> k{character.title()}ToyProp{{{{')
        header.extend('    cat::deform::Point{'+','.join(f'{v:.5f}' for v in point)+'},' for point in points)
        header.append('}};')
        visible=evidence[character+'-toy']['prop_visible']
        header.append(f'inline constexpr std::array<bool,{len(visible)}> k{character.title()}ToyPropVisible{{{{'+','.join('true' if v else 'false' for v in visible)+'}};')
    header.extend(['inline cat::deform::Point ToyProp(unsigned character,unsigned frame) {',
        '    const auto& points=character==8?kTuxedoToyProp:kCreamToyProp;',
        '    return points[std::min<unsigned>(frame,points.size()-1)];','}',
        'inline bool ToyPropVisible(unsigned character,unsigned frame) {',
        '    const auto& points=character==8?kTuxedoToyPropVisible:kCreamToyPropVisible;',
        '    return points[std::min<unsigned>(frame,points.size()-1)];','}','}'])
    (ROOT / 'src/video_action_contacts.generated.hpp').write_text('\n'.join(header) + '\n', encoding='utf-8', newline='\n')
    files = [p for p in sorted(DIRECTORY.rglob('*')) if p.is_file() and p.name not in ('manifest.json', 'provenance.json')]
    write_json(DIRECTORY / 'provenance.json', {'schema': 1, 'method': 'dropshot_video_extraction',
        'manifest_sha256': sha(manifest), 'precomputed_only': True,
        'files': [{'path': p.relative_to(DIRECTORY).as_posix(), 'sha256': sha(p)} for p in files]})
    print(f'Baked {len(RESOURCE)} action families for Cream and Tuxedo')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--only',nargs='+',choices=list(RESOURCE))
    parser.add_argument('--materials-only',action='store_true')
    parser.add_argument('--metadata-only',action='store_true',help='Regenerate contact/distance metadata and provenance without repainting PNGs')
    parser.add_argument('--png-optimizer',type=Path,help='Optional official oxipng executable; preserves exact RGBA8 pixels')
    args=parser.parse_args()
    PNG_OPTIMIZER=args.png_optimizer.resolve() if args.png_optimizer else None
    if PNG_OPTIMIZER and not PNG_OPTIMIZER.is_file():raise ValueError('PNG optimizer does not exist')
    main(args.only,args.materials_only,args.metadata_only)
