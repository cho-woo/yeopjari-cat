#include "../src/cat_mood.hpp"
#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
unsigned checks=0;
#define CHECK(x) do{++checks;if(!(x))throw std::runtime_error(#x);}while(false)
using cat::mood::Mood;
using cat::idle_gestures::Look;
using cat::idle_gestures::Sample;

void TheDayAndWhatJustHappened() {
    // One letter per hour of an undisturbed day: Sleepy, Alert, Content.
    std::string day;
    for(int hour=0;hour<24;++hour) {
        const auto mood=cat::mood::Of({hour});
        day+=mood==Mood::Sleepy?'S':mood==Mood::Alert?'A':mood==Mood::Content?'C':'?';
    }
    CHECK(day=="SSSSSSAAACCCCSSCCCAAAAAS");
    // A stroke outlasts play, play outlasts a nap, and each wears off.
    CHECK(cat::mood::Of({2,0,0,0})==Mood::Fond);
    CHECK(cat::mood::Of({2,cat::mood::kFondMs-1})==Mood::Fond);
    CHECK(cat::mood::Of({2,cat::mood::kFondMs})==Mood::Sleepy);
    CHECK(cat::mood::Of({11,-1,0,0})==Mood::Alert);
    CHECK(cat::mood::Of({11,-1,cat::mood::kPlayMs,0})==Mood::Sleepy);
    CHECK(cat::mood::Of({11,-1,-1,cat::mood::kDrowsyMs})==Mood::Content);
    CHECK(cat::mood::Of({11,-1,-1,-1})==Mood::Content);
}

void EveryLookBlinksWholeAndSmooth() {
    for(const auto mood:{Mood::Content,Mood::Alert,Mood::Fond,Mood::Sleepy}) {
        const auto look=cat::mood::LookOf(mood);
        bool shut=false;std::uint64_t held=0,longest=0,open=0,precise=0,total=0;
        for(std::uint64_t t=0;t<120000;++t) {
            const auto a=Sample(t,look),b=Sample(t+1,look);
            CHECK(std::isfinite(a.face.blink)&&a.face.blink>=0&&a.face.blink<=1);
            CHECK(std::abs(a.face.blink-b.face.blink)<.025);   // no lid ever jumps
            CHECK(std::abs(a.joints.headNod-b.joints.headNod)<.025);
            if(a.face.blink>=1){shut=true;longest=std::max(longest,++held);}else held=0;
            if(a.face.blink==0)++open;
            // A phrase always ends with the eyes open, so phrases join.
            if(t%4000>=3900)CHECK(a.face.blink==0);
            if(t%16==0){++total;precise+=cat::idle_gestures::NeedsFineCadence(t,look);}
        }
        CHECK(shut);
        // The eyes are open most of the time in every mood: no mood holds a lid.
        CHECK(open>120000*6/10);
        CHECK(precise*2<total);   // and the fast timer still rests more than it runs
        if(mood==Mood::Alert)CHECK(longest<60);
        if(mood==Mood::Fond)CHECK(longest>=690&&longest<=710);
        if(mood==Mood::Sleepy)CHECK(longest>=1490&&longest<=1510);
        if(mood==Mood::Content)CHECK(longest>=510&&longest<=530);
    }
    // Held shut is a still picture: the fast timer rests through it.
    const auto sleepy=cat::mood::LookOf(Mood::Sleepy);
    bool rested=false;
    for(std::uint64_t t=4000;t<8000;t+=8)
        if(Sample(t,sleepy).face.blink>=1&&!cat::idle_gestures::NeedsFineCadence(t,sleepy))rested=true;
    CHECK(rested);
}

void TheOldBlinkIsUntouchedAndLooksChangeBetweenBlinks() {
    for(std::uint64_t t=0;t<60000;t+=3) {
        const auto a=Sample(t),b=Sample(t,Look{});
        CHECK(a.face.blink==b.face.blink&&a.face.smile==0&&a.joints.headNod==b.joints.headNod);
    }
    const auto fond=cat::mood::LookOf(Mood::Fond),alert=cat::mood::LookOf(Mood::Alert);
    unsigned agreed=0,refused=0;
    for(std::uint64_t t=0;t<40000;t+=5) {
        if(cat::idle_gestures::Agree(t,fond,alert)) {
            ++agreed;CHECK(Sample(t,fond).face.blink==Sample(t,alert).face.blink);
        } else {++refused;CHECK(Sample(t,fond).face.blink>0||Sample(t,alert).face.blink>0);}
    }
    CHECK(agreed>refused&&refused>0);
}
}
int main() {
    try {TheDayAndWhatJustHappened();EveryLookBlinksWholeAndSmooth();TheOldBlinkIsUntouchedAndLooksChangeBetweenBlinks();
        std::cout<<"Cat mood: "<<checks<<" checks passed\n";return 0;
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
