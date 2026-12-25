#ifndef CHIPPER_FLTK_H
#define CHIPPER_FLTK_H

// If SDL_ONLY is set, we don't compile in any GUI support.
#ifndef SDL_ONLY
#include "tehGUI.h"
#include "tehBOOP.h"

#include <string>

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
    using std::string;

class chipperFLTK: public tehGUI, public tehSCREEN, public tehBOOP {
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

    // Inherited from tehSCREEN
/**
 * @brief Copies screen data from framebuffer to display surface.
 * 
 * Screen data is stored in a boolean array, with false being black, and true
 *  being white. A given implementation should ensure that the size of the data
 *  matches the product of the horizontal and vertical resolutions.
 * 
 * @param data Pointer to beginning of screen data.
 * @param size Length of the screen data.
 */
    void copy_screen(bool* data, int size);

/**
 * @brief Updates the renderer, and presents it.
 */
    void refresh_screen();

/**
 * @brief Sets the resolution of the video buffer.
 * 
 * @param w The video buffer's width.
 * @param h The video buffer's height.
 */
    void set_resolution(int w, int h);

/**
 * @brief Returns the width of the screen.
 * 
 * @return Width of the screen.
 */
    int get_width();

/**
 * @brief Returns the height of the screen.
 * 
 * @return Height of the screen.
 */
    int get_height();

    // Inherited from tehBOOP
/**
 * @brief Calls the implementation's event handling loop.
 */
    void process_keypad_events();

/**
 * @brief Checks to see if a given key is pressed.
 * 
 * @returns True, if the key is pressed, otherwise False.
 */
    bool is_key_pressed(unsigned char value) const;

/**
 * @brief Checks to see what key has been pressed.
 * 
 * NOTE: The implementation does not need to care about handling multiple
 *  keypresses.
 * 
 * TODO: This function makes me think that another refactor might be needed.
 *  - Why did I say this?
 * 
 * @returns A character representing the first valid keycode.
 */
    unsigned char get_key_pressed() const ;
} ;

}
#endif

#endif