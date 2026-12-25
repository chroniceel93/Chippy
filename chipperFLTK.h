#ifndef CHIPPER_FLTK_H
#define CHIPPER_FLTK_H

// If SDL_ONLY is set, we don't compile in any GUI support.
#ifndef SDL_ONLY
#include "tehGUI.h"

#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>

// Alright, let's sketch this out- 
// Window w/ dropdowns, display area, and status bar at the bottom.
// File -> Open Rom, Save State, Load State, Exit
// VM -> Pause, Reset, Settings
// Help -> Keybinds, About
// Stub out first, worry about functionality later
// Settings menu should have System Selection, support for individual quirks,
//  setting the interpreter speed 

namespace chippy{

class chipperFLTK: public tehGUI{
private:
    Fl_Window *main_window;
    Fl_Box *box;
    Fl_Button *paws;

    bool is_exit;
    bool is_paused;
public:
    chipperFLTK();
    ~chipperFLTK();

    void load_rom(std::string filename);

    static void pause_button_callback(Fl_Widget*, void* v);
    bool get_pause_state();

    chippy::systype get_quirks_mode();
    void set_quirks_mode(chippy::systype quirks_mode);

    int get_interpreter_speed();
    void set_interpreter_speed(int interpreter_speed);

    void process_gui_events();
    bool get_exit_state();
} ;

}
#endif

#endif