#pragma once

namespace cat::auto_quiet {
// Decides when the desktop actor steps aside on its own: a full-screen app on
// the cat's monitor (video, game, slideshow), a locked session or a display
// that is off. Nobody can see the cat then, so it neither draws nor covers
// the full-screen app. A person who shows the cat again during that time
// keeps it visible until the condition itself ends.
struct Signals {
    bool fullscreen=false;
    bool locked=false;
    bool displayOff=false;
    bool Any() const {return fullscreen||locked||displayOff;}
};

enum class Action {None,Hide,Show};

class State {
public:
    // hidden: the actor's current visibility. busy: menus or drags in progress.
    Action Update(const Signals& signals,bool hidden,bool busy) {
        const bool wanted=signals.Any();
        if(!wanted) {
            override_=false;
            if(autoHidden_) {autoHidden_=false;return hidden?Action::Show:Action::None;}
            return Action::None;
        }
        if(override_||busy||hidden)return Action::None;
        autoHidden_=true;
        return Action::Hide;
    }
    // Any visibility change the person makes takes ownership away from us.
    void PersonToggled(bool nowHidden) {
        if(autoHidden_&&!nowHidden)override_=true;
        autoHidden_=false;
    }
    bool AutoHidden() const {return autoHidden_;}
    bool Overridden() const {return override_;}
private:
    bool autoHidden_=false,override_=false;
};
}
