#pragma once
// Lossless, allocation-light packing for decoded sprite frames.
//
// Every motion frame used to stay resident as raw 32-bit pixels (about 4 bytes
// per pixel, ~170 MiB per coat). Frames are now kept packed with this QOI-style
// byte code and unpacked only when drawn. Unpacking returns the exact same
// premultiplied BGRA words, so every rendered pixel is unchanged.
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cat::frame_codec {

namespace detail {
constexpr std::uint8_t kIndex=0x00,kDiff=0x40,kLuma=0x80,kRun=0xc0,kRgb=0xfe,kRgba=0xff;
inline unsigned Hash(std::uint32_t p) {
    const unsigned a=p&0xff,b=(p>>8)&0xff,c=(p>>16)&0xff,d=p>>24;
    return (a*3+b*5+c*7+d*11)&63;
}
}

// Appends the packed form of `count` pixels to `out`. Returns false only if the
// input pointer is null while count is non-zero.
inline bool Encode(const std::uint32_t* pixels,std::size_t count,std::vector<std::uint8_t>& out) {
    using namespace detail;
    out.clear();
    if(!count)return true;
    if(!pixels)return false;
    out.reserve(count/2+16);
    std::uint32_t seen[64]{};
    std::uint32_t previous=0;
    unsigned run=0;
    for(std::size_t i=0;i<count;++i) {
        const auto p=pixels[i];
        if(p==previous) {
            if(++run==62){out.push_back(static_cast<std::uint8_t>(kRun|(run-1)));run=0;}
            continue;
        }
        if(run){out.push_back(static_cast<std::uint8_t>(kRun|(run-1)));run=0;}
        const unsigned h=Hash(p);
        if(seen[h]==p) {
            out.push_back(static_cast<std::uint8_t>(kIndex|h));
        } else {
            seen[h]=p;
            if((p>>24)==(previous>>24)) {
                const int d0=static_cast<std::int8_t>(static_cast<std::uint8_t>((p&0xff)-(previous&0xff)));
                const int d1=static_cast<std::int8_t>(static_cast<std::uint8_t>(((p>>8)&0xff)-((previous>>8)&0xff)));
                const int d2=static_cast<std::int8_t>(static_cast<std::uint8_t>(((p>>16)&0xff)-((previous>>16)&0xff)));
                const int l0=d0-d1,l2=d2-d1;
                if(d0>=-2&&d0<=1&&d1>=-2&&d1<=1&&d2>=-2&&d2<=1) {
                    out.push_back(static_cast<std::uint8_t>(kDiff|((d0+2)<<4)|((d1+2)<<2)|(d2+2)));
                } else if(d1>=-32&&d1<=31&&l0>=-8&&l0<=7&&l2>=-8&&l2<=7) {
                    out.push_back(static_cast<std::uint8_t>(kLuma|(d1+32)));
                    out.push_back(static_cast<std::uint8_t>(((l0+8)<<4)|(l2+8)));
                } else {
                    out.push_back(kRgb);
                    out.push_back(static_cast<std::uint8_t>(p));
                    out.push_back(static_cast<std::uint8_t>(p>>8));
                    out.push_back(static_cast<std::uint8_t>(p>>16));
                }
            } else {
                out.push_back(kRgba);
                out.push_back(static_cast<std::uint8_t>(p));
                out.push_back(static_cast<std::uint8_t>(p>>8));
                out.push_back(static_cast<std::uint8_t>(p>>16));
                out.push_back(static_cast<std::uint8_t>(p>>24));
            }
        }
        previous=p;
    }
    if(run)out.push_back(static_cast<std::uint8_t>(kRun|(run-1)));
    out.shrink_to_fit();
    return true;
}

// Unpacks exactly `count` pixels. Returns false (leaving `pixels` partly
// written) for truncated, overlong or otherwise malformed input.
inline bool Decode(const std::uint8_t* bytes,std::size_t size,std::uint32_t* pixels,std::size_t count) {
    using namespace detail;
    if(!count)return size==0;
    if(!bytes||!pixels)return false;
    std::uint32_t seen[64]{};
    std::uint32_t p=0;
    std::size_t at=0,written=0;
    const auto put=[&](std::uint32_t value){pixels[written++]=value;};
    while(written<count) {
        if(at>=size)return false;
        const std::uint8_t op=bytes[at++];
        if(op==kRgb) {
            if(size-at<3)return false;
            p=(p&0xff000000u)|bytes[at]|static_cast<std::uint32_t>(bytes[at+1])<<8|
                static_cast<std::uint32_t>(bytes[at+2])<<16;
            at+=3;
        } else if(op==kRgba) {
            if(size-at<4)return false;
            p=bytes[at]|static_cast<std::uint32_t>(bytes[at+1])<<8|
                static_cast<std::uint32_t>(bytes[at+2])<<16|static_cast<std::uint32_t>(bytes[at+3])<<24;
            at+=4;
        } else {
            switch(op&0xc0) {
            case kIndex:p=seen[op&63];put(p);continue;
            case kDiff: {
                const unsigned b0=((p&0xff)+((op>>4)&3)-2)&0xff;
                const unsigned b1=(((p>>8)&0xff)+((op>>2)&3)-2)&0xff;
                const unsigned b2=(((p>>16)&0xff)+(op&3)-2)&0xff;
                p=(p&0xff000000u)|b0|b1<<8|b2<<16;
                break;
            }
            case kLuma: {
                if(at>=size)return false;
                const int d1=(op&63)-32;const std::uint8_t next=bytes[at++];
                const int d0=d1+((next>>4)&15)-8,d2=d1+(next&15)-8;
                const unsigned b0=((p&0xff)+d0)&0xff,b1=(((p>>8)&0xff)+d1)&0xff,b2=(((p>>16)&0xff)+d2)&0xff;
                p=(p&0xff000000u)|b0|b1<<8|b2<<16;
                break;
            }
            default: {
                const std::size_t run=(op&63)+1u;
                if(run>count-written)return false;
                for(std::size_t i=0;i<run;++i)put(p);
                continue;
            }
            }
        }
        seen[Hash(p)]=p;put(p);
    }
    return at==size;
}

inline bool Decode(const std::vector<std::uint8_t>& packed,std::uint32_t* pixels,std::size_t count) {
    return Decode(packed.data(),packed.size(),pixels,count);
}

}  // namespace cat::frame_codec
