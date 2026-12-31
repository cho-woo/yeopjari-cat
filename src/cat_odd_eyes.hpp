#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cat::odd_eyes {
// The odd-eyed coat is drawn once, facing one way: its gold eye is the cat's
// right eye and its blue eye the left. Mirroring that drawing to face the other
// way would move each colour to the other eye, so the same cat would trade eye
// colours every time it turned round. After a mirrored draw the two irises
// trade hue instead. Only iris pixels change, and only their hue: shading,
// pupils, catchlights and every other pixel stay exactly as drawn.
struct Workspace {
    std::vector<std::uint8_t> kind;      // 0 none, 1 gold, 2 blue, +2 once visited
    std::vector<float> weight;
    std::vector<int> queue;
    struct Blob { int first=0,count=0,left=0,top=0,right=0,bottom=0; double x=0,y=0; std::uint8_t kind=0; };
    std::vector<Blob> blobs;
    std::vector<int> members;
};
struct Result { bool traded=false; int gold=0,blue=0; };
namespace detail {
constexpr float kGold=38.f,kBlue=204.5f;
inline float Smooth(float t) {t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);}
inline void Hsv(float r,float g,float b,float& h,float& s,float& v) {
    const float high=std::max({r,g,b}),low=std::min({r,g,b}),range=high-low;
    v=high;s=high>0?range/high:0;
    if(range<=0){h=0;return;}
    if(high==r)h=std::fmod((g-b)/range+6.f,6.f);
    else if(high==g)h=(b-r)/range+2;
    else h=(r-g)/range+4;
    h*=60;
}
inline void Rgb(float h,float s,float v,float& r,float& g,float& b) {
    h=std::fmod(std::fmod(h,360.f)+360.f,360.f)/60;
    const float c=v*s,x=c*(1-std::abs(std::fmod(h,2.f)-1)),m=v-c;
    r=g=b=0;
    if(h<1){r=c;g=x;}else if(h<2){r=x;g=c;}else if(h<3){g=c;b=x;}
    else if(h<4){g=x;b=c;}else if(h<5){r=x;b=c;}else{r=c;b=x;}
    r+=m;g+=m;b+=m;
}
}
// Premultiplied BGRA, top-down, `stride` pixels per row.
inline Result Trade(std::uint32_t* pixels,int width,int height,int stride,Workspace& work) {
    using namespace detail;
    Result result;
    if(!pixels||width<8||height<8||stride<width||width>4096||height>4096)return result;
    const std::size_t count=static_cast<std::size_t>(width)*height;
    work.kind.assign(count,0);work.weight.resize(count);
    bool gold=false,blue=false;
    for(int y=0;y<height;++y)for(int x=0;x<width;++x) {
        const auto pixel=pixels[static_cast<std::size_t>(y)*stride+x];
        const unsigned alpha=pixel>>24;
        if(alpha<232)continue;
        const unsigned red=(pixel>>16)&255,green=(pixel>>8)&255,blueChannel=pixel&255;
        const unsigned high=std::max({red,green,blueChannel}),low=std::min({red,green,blueChannel});
        // Cheap rejection of fur, pupils and catchlights before any division.
        if(high<18||(high-low)*5<high)continue;
        float h,s,v;Hsv(red*255.f/alpha,green*255.f/alpha,blueChannel*255.f/alpha,h,s,v);v/=255;
        const float strength=Smooth((s-.20f)/.14f)*Smooth((v-.07f)/.06f);
        if(strength<=0)continue;
        const float toGold=std::abs(h-kGold),toBlue=std::abs(h-kBlue);
        const std::size_t index=static_cast<std::size_t>(y)*width+x;
        if(toGold<9){work.kind[index]=1;work.weight[index]=strength*Smooth((9-toGold)/3);gold=true;}
        else if(toBlue<16){work.kind[index]=2;work.weight[index]=strength*Smooth((16-toBlue)/4);blue=true;}
    }
    if(!gold||!blue)return result;
    // Group each colour into blobs. A catchlight or pupil splits an iris, so
    // neighbours two pixels away still belong together.
    work.blobs.clear();work.members.clear();work.queue.clear();
    for(std::size_t start=0;start<count;++start) {
        const auto kind=work.kind[start];
        if(kind!=1&&kind!=2)continue;
        Workspace::Blob blob;blob.kind=kind;blob.first=static_cast<int>(work.members.size());
        blob.left=blob.top=1<<30;blob.right=blob.bottom=-1;
        work.queue.clear();work.queue.push_back(static_cast<int>(start));work.kind[start]=kind+2;
        for(std::size_t head=0;head<work.queue.size();++head) {
            const int index=work.queue[head],x=index%width,y=index/width;
            work.members.push_back(index);++blob.count;blob.x+=x;blob.y+=y;
            blob.left=std::min(blob.left,x);blob.right=std::max(blob.right,x);
            blob.top=std::min(blob.top,y);blob.bottom=std::max(blob.bottom,y);
            for(int dy=-2;dy<=2;++dy)for(int dx=-2;dx<=2;++dx) {
                const int nx=x+dx,ny=y+dy;
                if(nx<0||ny<0||nx>=width||ny>=height)continue;
                const int next=ny*width+nx;
                if(work.kind[next]==kind){work.kind[next]=kind+2;work.queue.push_back(next);}
            }
        }
        blob.x/=blob.count;blob.y/=blob.count;work.blobs.push_back(blob);
    }
    // The pair of eyes is one gold and one blue blob of like size, each
    // compact, a short way apart. A toy feather, a fish or a food bowl in the
    // same drawing is the wrong size, the wrong shape or too far away.
    const Workspace::Blob* bestGold=nullptr;const Workspace::Blob* bestBlue=nullptr;double best=1e9;
    const auto radius=[](const Workspace::Blob& blob){return std::sqrt(blob.count/3.14159265);};
    const auto compact=[&](const Workspace::Blob& blob) {
        const double r=radius(blob);
        return blob.count>=5&&std::max(blob.right-blob.left,blob.bottom-blob.top)+1<=5*r+3;
    };
    for(const auto& a:work.blobs) {
        if(a.kind!=1||!compact(a))continue;
        for(const auto& b:work.blobs) {
            if(b.kind!=2||!compact(b))continue;
            const double ratio=static_cast<double>(a.count)/b.count;
            if(ratio<.22||ratio>4.5)continue;
            const double apart=std::hypot(a.x-b.x,a.y-b.y)/(radius(a)+radius(b));
            if(apart<1.0||apart>6.0)continue;
            const double cost=std::abs(std::log(ratio))+.35*std::abs(apart-3)-.002*(a.count+b.count);
            if(cost<best){best=cost;bestGold=&a;bestBlue=&b;}
        }
    }
    if(!bestGold||!bestBlue)return result;
    const auto shift=[&](const Workspace::Blob& blob,float degrees) {
        for(int i=blob.first;i<blob.first+blob.count;++i) {
            const int index=work.members[i],x=index%width,y=index/width;
            auto& pixel=pixels[static_cast<std::size_t>(y)*stride+x];
            const unsigned alpha=pixel>>24;
            const float scale=255.f/alpha;
            const float red=((pixel>>16)&255)*scale,green=((pixel>>8)&255)*scale,blueChannel=(pixel&255)*scale;
            float h,s,v;Hsv(red,green,blueChannel,h,s,v);
            float r,g,b;Rgb(h+degrees,s,v,r,g,b);
            const float w=work.weight[index],back=alpha/255.f;
            const auto channel=[&](float from,float to) {
                return static_cast<std::uint32_t>(std::clamp(std::lround((from+(to-from)*w)*back),0L,static_cast<long>(alpha)));
            };
            pixel=(static_cast<std::uint32_t>(alpha)<<24)|(channel(red,r)<<16)|(channel(green,g)<<8)|channel(blueChannel,b);
        }
    };
    shift(*bestGold,kBlue-kGold);shift(*bestBlue,kGold-kBlue);
    result.traded=true;result.gold=bestGold->count;result.blue=bestBlue->count;
    return result;
}
} // namespace cat::odd_eyes
