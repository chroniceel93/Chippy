#ifndef SDL_ONLY
#include "chipperFLTK.h"

using namespace chippy;

/** int chipperFLTK::run(int argc, char * argv[]) {
    Fl_Window *window = new Fl_Window(340,180);
    Fl_Box *box = new Fl_Box(20,40,300,100,"Hello, World!");
    window->end();
    window->show(argc, argv);
    return Fl::run();
} */

chipperFLTK::chipperFLTK() {
    this->main_window = new Fl_Window(340, 180);
    // this->box = new Fl_Box(20, 40, 300, 100, "Hello, World!");
    // this->box->box(FL_UP_BOX);
    // this->box->labelfont(FL_BOLD + FL_ITALIC);
    // this->box->labelsize(36);
    // this->box->labeltype(FL_SHADOW_LABEL);
    this->paws = new Fl_Button(0, 0, 100, 32, "Pause");
    this->paws->type(FL_TOGGLE_BUTTON);
    this->paws->callback(pause_button_callback, static_cast<void*>(this));
    this->box = new Fl_Box(100, 0, 200, 32, "To_Init");
    this->main_window->end();
    this->main_window->show();
    this->is_exit = false;
    this->is_paused = false;
    return;
}

chipperFLTK::~chipperFLTK() {
    return;
}

void chipperFLTK::load_rom(std::string filename) {
    return;
}

void chipperFLTK::pause_button_callback(Fl_Widget*, void* v) {
    chipperFLTK *temp = static_cast<chipperFLTK*>(v);
    temp->is_paused = static_cast<bool>(temp->paws->value());
    return;
}

bool chipperFLTK::get_pause_state() {
    return this->is_paused;
}

chippy::systype chipperFLTK::get_quirks_mode() {
    return chippy::CHIP8;
}

void chipperFLTK::set_quirks_mode(chippy::systype quirks_mode) {
    return;
}

int chipperFLTK::get_interpreter_speed() {
    return 0;
}

void chipperFLTK::set_interpreter_speed(int interpreter_speed) {
    return;
}

void chipperFLTK::process_gui_events() {
    if (Fl::check() == 0) {
        this->is_exit = true;
    }
    return;
}

bool chipperFLTK::get_exit_state() {
    return this->is_exit;
}

// STUB
void chipperFLTK::copy_screen(bool* data, int size) {
    return;
}

// STUB
void chipperFLTK::refresh_screen() {
    return;
}

// STUB
void chipperFLTK::set_resolution(int w, int h) {
    return;
}

// STUB 
int chipperFLTK::get_width() {
    return 0;
}

// STUB
int chipperFLTK::get_height() {
    return 0;
}

// STUB
void chipperFLTK::process_keypad_events() {
    return;
}

// STUB
bool chipperFLTK::is_key_pressed(unsigned char value) const {
    return false;
}

// STUB
unsigned char chipperFLTK::get_key_pressed() const {
    return '0';
}

#endif
