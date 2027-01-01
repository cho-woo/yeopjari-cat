#pragma once

#include "cat_idle_gestures.hpp"
#include <cstdint>

// What the cat feels like just now, from the few things a house cat's day
// turns on, and how that shows while it sits. Only the seated drawing has lids
// to move; a cat that walks, runs or jumps is a film with its eyes open.
//
// Sources: Humphrey et al. 2020 (a slow blink, narrowing then closing for over
// half a second, is a friendly signal that cats give and answer); Evangelista
// et al. 2019 (eyes held part shut are a sign of pain, so no mood holds them
// there); Parker et al. 2022 (indoor cats are most active around dawn and dusk
// and when their people are about, least in the small hours and after noon).
namespace cat::mood {

enum class Mood { Content, Alert, Fond, Sleepy };

struct Signals {
    int localHour=12;
    // Milliseconds since each, or negative when it has not happened this run.
    std::int64_t sincePetMs=-1,sincePlayMs=-1,sinceWakeMs=-1;
};

inline constexpr std::int64_t kFondMs=150000,kPlayMs=25000,kDrowsyMs=45000;

inline Mood Of(const Signals& signals) noexcept {
    const auto within=[](std::int64_t since,std::int64_t limit) {return since>=0&&since<limit;};
    if(within(signals.sincePetMs,kFondMs))return Mood::Fond;       // stroked: the trust lingers
    if(within(signals.sincePlayMs,kPlayMs))return Mood::Alert;     // still keyed up from play
    if(within(signals.sinceWakeMs,kDrowsyMs))return Mood::Sleepy;  // not quite awake yet
    const int hour=signals.localHour;
    if(hour>=23||hour<6)return Mood::Sleepy;
    if(hour<9||(hour>=18&&hour<23))return Mood::Alert;             // dawn and dusk
    if(hour>=13&&hour<15)return Mood::Sleepy;                      // the after-lunch lull
    return Mood::Content;
}

inline idle_gestures::Look LookOf(Mood mood) noexcept {
    switch(mood) {
    case Mood::Fond:return {1,0,700,0};      // a slow blink in every phrase
    case Mood::Sleepy:return {2,1,1500,.3};  // long nods with the head sinking
    case Mood::Alert:return {0,2,0,0};       // eyes open, blinking half as often
    default:return {3,1,520,0};              // now and then a slow blink among ordinary ones
    }
}

} // namespace cat::mood
