#ifndef CHIPPER_FLTK_H
#define CHIPPER_FLTK_H

// If SDL_ONLY is set, we don't compile in any GUI support.
#ifndef SDL_ONLY
// #include "chipperGUI.h"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>

namespace chippy{

class chipperFLTK {
public:
    int run(int argc, char * argv[]);
};

}
#endif

#endif