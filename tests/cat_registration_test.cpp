#include "cat_registration.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>

#define CHECK(condition) do { if(!(condition)) { std::cerr<<"line "<<__LINE__<<": "<<#condition<<'\n';return EXIT_FAILURE; } } while(false)

int main() {
    using cat::registration::Lead;using Clip=cat::sprite_sequence::Clip;
    for(const unsigned coat:{0u,8u,10u}) {
        const bool tuxedo=coat==8;
        // Strides stay on their exported anchors: only entrances, exits and
        // skids are moved, and each of them meets its neighbour.
        for(unsigned frame=0;frame<157;++frame)CHECK(Lead(coat,Clip::Walk,frame)==0);
        for(unsigned frame=0;frame<106;++frame)CHECK(Lead(coat,Clip::Run,frame)==0);
        CHECK(Lead(coat,Clip::Walk,157)==0);                      // Stands up out of the seat, in place.
        CHECK(Lead(coat,Clip::Walk,192)==(tuxedo?6:0));           // ...onto the stride.
        CHECK(Lead(coat,Clip::Walk,193)==(tuxedo?-6:-8));         // The sit-down opens a step ahead
        CHECK(Lead(coat,Clip::Walk,201)==0&&Lead(coat,Clip::Walk,228)==0); // and settles in place.
        CHECK(Lead(coat,Clip::Run,106)==(tuxedo?9:0)&&Lead(coat,Clip::Run,117)==0);
        CHECK(Lead(coat,Clip::Run,129)==9);                       // The deceleration ends behind the walk.
        for(const auto stop:{Clip::Brake,Clip::Slide,Clip::Stumble}) {
            CHECK(Lead(coat,stop,0)==9&&Lead(coat,stop,35)==0&&Lead(coat,stop,96)==0);
        }
        // No frame steps: a correction must not itself become a jump.
        for(const auto clip:{Clip::Walk,Clip::Run,Clip::Brake})for(unsigned frame=1;frame<229;++frame) {
            const bool seam=(clip==Clip::Walk&&(frame==157||frame==193))||(clip==Clip::Run&&(frame==106||frame==118));
            if(!seam)CHECK(std::abs(Lead(coat,clip,frame)-Lead(coat,clip,frame-1))<=2.5);
        }
        // Films with a paw or prop contact keep their exported registration.
        for(const auto clip:{Clip::Punch,Clip::BallPlay,Clip::Reach,Clip::Climb,Clip::Eat,Clip::Groom,Clip::Jump})
            for(unsigned frame=0;frame<229;++frame)CHECK(Lead(coat,clip,frame)==0);
        const double arrival=cat::registration::RunArrivalPhase(coat);
        CHECK(arrival>=0&&arrival<1);
        if(!tuxedo)CHECK(arrival==cat::video_actions::GaitArrivalPhase(coat,true));
        else CHECK(std::abs(cat::video_actions::RunSourcePhase(coat,arrival)*106-19.5)<1e-6);
    }
    std::cout<<"Gait film registration: strides untouched, entrances, exits and skids meet their neighbours, contact films untouched\n";
    return EXIT_SUCCESS;
}
