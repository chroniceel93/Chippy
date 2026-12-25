#ifndef CHIPPER_FLTK_H
#define CHIPPER_FLTK_H

// If SDL_ONLY is set, we don't compile in any GUI support.
#ifndef SDL_ONLY
// #include "chipperGUI.h"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>

namespace chippy{

// Alright, let's sketch this out- 
// Window w/ dropdowns, display area, and status bar at the bottom.
// File -> Open Rom, Save State, Load State, Exit
// VM -> Pause, Reset, Settings
// Help -> Keybinds, About
// Stub out first, worry about functionality later
// Settings menu should have System Selection, support for individual quirks,
//  setting the interpreter speed 

class chipperFLTK {
public:
    int run(int argc, char * argv[]);
};

}
#endif

#endif