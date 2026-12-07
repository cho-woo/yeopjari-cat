#include "cat_auto_quiet.hpp"
#include <cstdio>
#include <cstdlib>
using namespace cat::auto_quiet;
static int checks=0;
#define CHECK(x) do{++checks;if(!(x)){std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x);std::exit(1);}}while(0)
int main() {
    {   // Full-screen video hides, then returns the cat afterwards.
        State s;bool hidden=false;
        CHECK(s.Update({},hidden,false)==Action::None);
        CHECK(s.Update({true,false,false},hidden,false)==Action::Hide);hidden=true;
        CHECK(s.AutoHidden());
        CHECK(s.Update({true,false,false},hidden,false)==Action::None);
        CHECK(s.Update({},hidden,false)==Action::Show);hidden=false;
        CHECK(!s.AutoHidden());
        CHECK(s.Update({},hidden,false)==Action::None);
    }
    {   // A person's own hide is never undone automatically.
        State s;bool hidden=true;s.PersonToggled(true);
        CHECK(s.Update({false,true,false},hidden,false)==Action::None);
        CHECK(s.Update({},hidden,false)==Action::None);
    }
    {   // Showing the cat during a full-screen app is respected until it ends.
        State s;bool hidden=false;
        CHECK(s.Update({true,false,false},hidden,false)==Action::Hide);hidden=true;
        s.PersonToggled(false);hidden=false;
        CHECK(s.Overridden());
        for(int i=0;i<5;++i)CHECK(s.Update({true,false,false},hidden,false)==Action::None);
        CHECK(s.Update({},hidden,false)==Action::None);
        CHECK(s.Update({false,false,true},hidden,false)==Action::Hide);
    }
    {   // Menus and drags are never interrupted.
        State s;
        CHECK(s.Update({false,true,false},false,true)==Action::None);
        CHECK(!s.AutoHidden());
        CHECK(s.Update({false,true,false},false,false)==Action::Hide);
    }
    {   // Already auto-hidden and the person hides again: stays theirs.
        State s;bool hidden=false;
        CHECK(s.Update({false,false,true},hidden,false)==Action::Hide);hidden=true;
        s.PersonToggled(false);hidden=false;s.PersonToggled(true);hidden=true;
        CHECK(s.Update({},hidden,false)==Action::None);
        CHECK(hidden);
    }
    std::printf("Auto quiet: %d checks passed\n",checks);
}
