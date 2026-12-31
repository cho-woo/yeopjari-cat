#include "cat_odd_eyes.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

#define CHECK(condition) do { if(!(condition)) { std::cerr<<"line "<<__LINE__<<": "<<#condition<<'\n';return EXIT_FAILURE; } } while(false)

namespace {
constexpr int W=120,H=90;
constexpr std::uint32_t White=0xFFF4F1EC,Gold=0xFFD9A441,Blue=0xFF4FA3D9,Pupil=0xFF1A1208,Pink=0xFFF2B8C0;
using Image=std::vector<std::uint32_t>;
void Disc(Image& image,int cx,int cy,int radius,std::uint32_t colour) {
    for(int y=-radius;y<=radius;++y)for(int x=-radius;x<=radius;++x)
        if(x*x+y*y<=radius*radius)image[(cy+y)*W+cx+x]=colour;
}
double Hue(std::uint32_t pixel) {
    const double r=((pixel>>16)&255)/255.,g=((pixel>>8)&255)/255.,b=(pixel&255)/255.;
    const double high=std::max({r,g,b}),low=std::min({r,g,b});
    if(high==low)return -1;
    double hue=high==r?(g-b)/(high-low):high==g?2+(b-r)/(high-low):4+(r-g)/(high-low);
    hue*=60;return hue<0?hue+360:hue;
}
bool Golden(std::uint32_t pixel){const double hue=Hue(pixel);return hue>25&&hue<52;}
bool Bluish(std::uint32_t pixel){const double hue=Hue(pixel);return hue>188&&hue<222;}
// A white face with one gold and one blue iris, pupils, pink ears and nose.
Image Face(std::uint32_t left,std::uint32_t right) {
    Image image(W*H,0);
    Disc(image,60,45,34,White);Disc(image,36,16,6,Pink);Disc(image,84,16,6,Pink);Disc(image,60,56,2,Pink);
    Disc(image,46,44,7,left);Disc(image,74,44,7,right);Disc(image,46,44,3,Pupil);Disc(image,74,44,3,Pupil);
    return image;
}
}

int main() {
    cat::odd_eyes::Workspace work;
    // A mirrored drawing shows blue where gold belongs. The trade puts each
    // colour back and changes nothing but the two irises.
    auto mirrored=Face(Blue,Gold);const auto before=mirrored;
    const auto result=cat::odd_eyes::Trade(mirrored.data(),W,H,W,work);
    CHECK(result.traded);
    CHECK(Golden(mirrored[44*W+41])&&Bluish(mirrored[44*W+79]));
    std::size_t changed=0;
    for(int y=0;y<H;++y)for(int x=0;x<W;++x) {
        if(mirrored[y*W+x]==before[y*W+x])continue;
        ++changed;
        const bool leftIris=(x-46)*(x-46)+(y-44)*(y-44)<=49,rightIris=(x-74)*(x-74)+(y-44)*(y-44)<=49;
        CHECK(leftIris||rightIris);
        CHECK((mirrored[y*W+x]>>24)==255);
    }
    CHECK(changed>150);
    CHECK(mirrored[44*W+46]==Pupil&&mirrored[16*W+36]==Pink&&mirrored[56*W+60]==Pink&&mirrored[70*W+60]==White);
    // Turning back trades them again: the same call serves either direction.
    auto twice=mirrored;CHECK(cat::odd_eyes::Trade(twice.data(),W,H,W,work).traded);
    CHECK(Bluish(twice[44*W+41])&&Golden(twice[44*W+79]));
    // Closed or hidden eyes, a single coloured prop and an empty canvas are left alone.
    auto closed=Face(White,White);const auto closedBefore=closed;
    CHECK(!cat::odd_eyes::Trade(closed.data(),W,H,W,work).traded&&closed==closedBefore);
    auto toy=Face(White,White);Disc(toy,100,78,8,Blue);const auto toyBefore=toy;
    CHECK(!cat::odd_eyes::Trade(toy.data(),W,H,W,work).traded&&toy==toyBefore);
    Image empty(W*H,0);CHECK(!cat::odd_eyes::Trade(empty.data(),W,H,W,work).traded);
    CHECK(!cat::odd_eyes::Trade(nullptr,W,H,W,work).traded);
    std::cout<<"Odd-eye mirror: irises trade colour either way, everything else untouched, props and closed eyes ignored\n";
    return EXIT_SUCCESS;
}
