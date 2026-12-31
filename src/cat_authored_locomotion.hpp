#pragma once

#include <cmath>
#include <algorithm>

namespace cat::authored_locomotion {

enum class Mode { Walk, Run };

// The registered artwork supplies stride lengths in logical pixels at the
// common 110 px adult reference. Hosts apply nutrition width to those lengths;
// input travel has already been divided by DPI and real-age growth.
// There is deliberately no independent animation-rate cap: slowing the paws
// while Box2D keeps moving would make the whole painted animal skate.
class Cycle {
public:
    static constexpr double RunEnterSpeed = 60;
    static constexpr double RunExitSpeed = 45;

    bool Configure(double walkStride, double runStride, double nominalWalkSpeed=0) {
        if (!ValidStride(walkStride) || !ValidStride(runStride) ||
                !std::isfinite(nominalWalkSpeed) || nominalWalkSpeed<0 || nominalWalkSpeed>16384) return false;
        walkStride_ = walkStride;
        runStride_ = runStride;
        runEnterSpeed_=std::max(RunEnterSpeed,nominalWalkSpeed*1.35);
        runExitSpeed_=std::max(RunExitSpeed,nominalWalkSpeed*1.15);
        return true;
    }
    void Reset() {
        phase_ = 0;
        mode_ = Mode::Walk;
        stillSeconds_=0;hasWalked_=false;shift_=0;
    }
    // The run film opens with its own acceleration out of a walk and closes
    // with the deceleration back into one. A change of gait plays that film
    // for its recorded length and then joins the other loop at the fraction
    // whose drawing continues it, instead of cutting from one loop's current
    // drawing to an unrelated drawing of the other. Zero lengths switch as
    // before.
    bool ConfigureShift(double enterSeconds,double exitSeconds,double runArrival,double walkArrival) {
        const auto length=[](double value){return std::isfinite(value)&&value>=0&&value<=10;};
        const auto fraction=[](double value){return std::isfinite(value)&&value>=0&&value<1;};
        if(!length(enterSeconds)||!length(exitSeconds)||!fraction(runArrival)||!fraction(walkArrival)) {
            enterSeconds_=exitSeconds_=0;shift_=0;return false;
        }
        enterSeconds_=enterSeconds;exitSeconds_=exitSeconds;runArrival_=runArrival;walkArrival_=walkArrival;
        if((shift_>0&&enterSeconds_==0)||(shift_<0&&exitSeconds_==0))shift_=0;
        return true;
    }
    bool Shifting() const {return shift_!=0;}
    bool ShiftToRun() const {return shift_>0;}
    double ShiftSeconds() const {return shiftElapsed_;}
    void BeginShift(bool toRun) {
        if((toRun?enterSeconds_:exitSeconds_)>0){shift_=toRun?1:-1;shiftElapsed_=0;}
    }
    bool Configured() const { return walkStride_ > 0 && runStride_ > 0; }
    double Phase() const { return phase_; }
    bool SetPhase(double phase) {
        if(!std::isfinite(phase)||phase<0||phase>1)return false;
        phase_=phase==1?0:phase;shift_=0;
        // An explicit source-boundary seed is the new planted stance. Do not
        // erase it on the first moving sample after the entrance's stillness.
        stillSeconds_=0;
        return true;
    }
    Mode CurrentMode() const { return mode_; }
    double Stride() const { return mode_ == Mode::Run ? runStride_ : walkStride_; }
    double RunEnterThreshold() const {return runEnterSpeed_;}
    double RunExitThreshold() const {return runExitSpeed_;}
    bool Standing() const {return hasWalked_ && stillSeconds_>=.10;}
    bool RecentWalk() const {return hasWalked_ && stillSeconds_<1.2;}

    bool Advance(double signedDistance, double seconds, bool walking, bool grounded) {
        if (!std::isfinite(signedDistance) || !std::isfinite(seconds) || seconds < 0 ||
                (seconds == 0 && signedDistance != 0)) {
            Reset();
            return false;
        }
        // Carrying a cat with its window, falling off a support, pauses and
        // blocked movement cannot consume a step or switch its painted gait.
        if (!Configured() || seconds == 0)
            return true;
        if (!grounded) {stillSeconds_=0;hasWalked_=false;shift_=0;return true;}
        const double distance = std::abs(signedDistance);
        const double speed = distance / seconds;
        if (!std::isfinite(speed)) { Reset(); return false; }
        if(speed<=.5) stillSeconds_=std::min(10.0,stillSeconds_+seconds);
        if(!walking)shift_=0;
        if(!walking || distance==0)return true;
        if(speed>.5) {
            if(stillSeconds_>=.18) {phase_=0;mode_=Mode::Walk;shift_=0;}
            stillSeconds_=0;hasWalked_=true;
        }
        if (mode_ == Mode::Walk && speed >= runEnterSpeed_) {mode_ = Mode::Run;if(!shift_)BeginShift(true);}
        else if (mode_ == Mode::Run && speed <= runExitSpeed_) {mode_ = Mode::Walk;if(!shift_)BeginShift(false);}
        const double advance = distance / Stride();
        if (!std::isfinite(advance)) { Reset(); return false; }
        phase_ = std::fmod(phase_ + advance, 1.0);
        if (phase_ > 1 - 1e-12) phase_ = 0;
        if(shift_) {
            shiftElapsed_+=seconds;
            const bool toRun=shift_>0;
            if(shiftElapsed_>=(toRun?enterSeconds_:exitSeconds_)) {
                shift_=0;
                // The body may have slowed or sped up again meanwhile; then
                // the opposite film carries it back.
                if((mode_==Mode::Run)==toRun)phase_=toRun?runArrival_:walkArrival_;
                else BeginShift(!toRun);
            }
        }
        return true;
    }

private:
    static bool ValidStride(double value) {
        return std::isfinite(value) && value > 0 && value <= 16384;
    }
    double walkStride_ = 0, runStride_ = 0, phase_ = 0;
    double stillSeconds_=0;
    double enterSeconds_=0,exitSeconds_=0,runArrival_=0,walkArrival_=0,shiftElapsed_=0;
    int shift_=0; // +1 accelerating into the run, -1 slowing into the walk.
    double runEnterSpeed_=RunEnterSpeed,runExitSpeed_=RunExitSpeed;
    bool hasWalked_=false;
    Mode mode_ = Mode::Walk;
};
} // namespace cat::authored_locomotion
