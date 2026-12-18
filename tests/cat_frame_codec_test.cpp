#include "../src/cat_frame_codec.hpp"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

namespace {
int failures=0;
void Expect(bool ok,const char* what){if(!ok){std::cerr<<"FAIL: "<<what<<'\n';++failures;}}
bool RoundTrip(const std::vector<std::uint32_t>& in,std::size_t* packedSize=nullptr) {
    std::vector<std::uint8_t> packed;
    if(!cat::frame_codec::Encode(in.data(),in.size(),packed))return false;
    if(packedSize)*packedSize=packed.size();
    std::vector<std::uint32_t> out(in.size(),0xdeadbeef);
    return cat::frame_codec::Decode(packed,out.data(),out.size())&&out==in;
}
}

int main() {
    Expect(RoundTrip({}),"empty");
    Expect(RoundTrip({0}),"single transparent");
    Expect(RoundTrip({0xff102030}),"single opaque");
    std::mt19937 random(7);
    for(int trial=0;trial<200;++trial) {
        std::vector<std::uint32_t> pixels(1+random()%5000);
        for(auto& p:pixels)p=random();
        Expect(RoundTrip(pixels),"random words");
    }
    // Sprite-like: transparent margins, soft alpha edge, smooth premultiplied fur.
    std::size_t packed=0;
    std::vector<std::uint32_t> sprite(120*110,0);
    for(int y=20;y<100;++y)for(int x=15;x<105;++x) {
        const unsigned a=(x<18||x>101||y<23)?static_cast<unsigned>(80+(x*7+y*3)%170):255u;
        const unsigned r=std::min(a,180u+(x/9)),gr=std::min(a,150u+(y/11)),b=std::min(a,120u+((x+y)/13));
        sprite[static_cast<std::size_t>(y)*120+x]=b|gr<<8|r<<16|a<<24;
    }
    Expect(RoundTrip(sprite,&packed),"sprite round trip");
    Expect(packed*3<sprite.size()*4,"sprite packs to under a third");
    // Long runs over the 62-pixel run limit and repeated colors via the index.
    std::vector<std::uint32_t> runs(1000,0x80402010);runs[500]=0x01020304;runs[999]=0x80402010;
    Expect(RoundTrip(runs),"runs");
    // Malformed input never overruns and is rejected.
    std::vector<std::uint8_t> bytes;cat::frame_codec::Encode(sprite.data(),sprite.size(),bytes);
    std::vector<std::uint32_t> out(sprite.size());
    for(std::size_t cut:{std::size_t{0},std::size_t{1},bytes.size()/2,bytes.size()-1})
        Expect(!cat::frame_codec::Decode(bytes.data(),cut,out.data(),out.size()),"truncated input rejected");
    auto longer=bytes;longer.push_back(0xc0);
    Expect(!cat::frame_codec::Decode(longer,out.data(),out.size()),"trailing bytes rejected");
    Expect(!cat::frame_codec::Decode(bytes,out.data(),out.size()-1),"short output rejected");
    const std::vector<std::uint8_t> overrun{0xff,1,2,3,4,0xfd};
    std::vector<std::uint32_t> two(2);
    Expect(!cat::frame_codec::Decode(overrun,two.data(),two.size()),"run past the end rejected");
    if(failures)return 1;
    std::cout<<"cat_frame_codec_test passed\n";
}
