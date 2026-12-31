#pragma once
#include "cat_sprite_sequence.hpp"
#include "video_action_contacts.generated.hpp"
#include <algorithm>

namespace cat::registration {
// Puts the films a moving cat passes through on the walking cat's registration.
//
// Each exported anchor keeps its film where its own source had it, and the
// sources do not agree: the skids begin nine pixels behind the running cat,
// the run's deceleration ends nine behind the walk it returns to, the walk's
// sit-down opens a step ahead of the stride, and the tuxedo's own entrances
// start or end on its standing pose. Wherever one of these handed over to
// another the whole cat jumped sideways by that much in a single frame.
//
// Lead() is how far ahead, the way the cat faces, a source drawing is drawn of
// its exported anchor, in source pixels at the film's reference height. It was
// measured by laying consecutive drawings of the running application over one
// another at every such join, for each coat. Only films without a prop or a
// paw contact are listed: their physical root and clocks are untouched.
inline double Ramp(unsigned frame,unsigned from,unsigned to,double a,double b) {
    if(frame<=from)return a;
    if(frame>=to)return b;
    return a+(b-a)*(frame-from)/double(to-from);
}
inline double Lead(unsigned character,cat::sprite_sequence::Clip clip,unsigned frame) {
    using Clip=cat::sprite_sequence::Clip;
    constexpr unsigned WalkIntro=157,WalkOutro=193,RunIntro=106,RunOutro=118;
    const bool tuxedo=character==8;
    switch(clip) {
    case Clip::Brake:case Clip::Slide:case Clip::Stumble: {
        // These begin on the standing pose and skid into the seat, which is in place.
        const double t=std::min(1.0,frame/35.0);
        return 9*(1-t*t*(3-2*t));
    }
    case Clip::Run:
        // The exit settles back onto the standing pose.
        if(frame>=RunOutro)return tuxedo?Ramp(frame,124,129,5,9):Ramp(frame,123,129,0,9);
        // The tuxedo's entrance starts from it as well.
        if(tuxedo&&frame>=RunIntro)return frame<=112?Ramp(frame,108,112,9,3):Ramp(frame,112,117,3,0);
        return 0;
    case Clip::Walk:
        // The exit opens a step ahead of the stride. Let the cat glide into it.
        if(frame>=WalkOutro) {
            const double left=1-std::min(1.0,(frame-WalkOutro)/8.0);
            return -(tuxedo?6:8)*left*left;
        }
        // The tuxedo's entrance ends on the standing pose instead of the stride.
        if(tuxedo&&frame>=WalkIntro)return Ramp(frame,177,186,0,6);
        return 0;
    default:return 0;
    }
}
// The fraction of the run loop that continues the last drawing of the run
// film's acceleration, for a cat that sped up by itself.
inline double RunArrivalPhase(unsigned character) {
    // The tuxedo's acceleration ends stretched out with the tail level. Its
    // loop shows that around the twentieth drawing; the keyboard's arrival
    // is a gathered stride with the tail raised.
    if(character==8)return (cat::video_actions::kTuxedoRunDistance[19]+cat::video_actions::kTuxedoRunDistance[20])/2;
    return cat::video_actions::GaitArrivalPhase(character,true);
}
} // namespace cat::registration
