#ifndef SDL_ONLY

#include "chipperFLTK.h"

using namespace chippy;

int chipperFLTK::run(int argc, char * argv[]) {
    Fl_Window *window = new Fl_Window(340,180);
    Fl_Box *box = new Fl_Box(20,40,300,100,"Hello, World!");
    window->end();
    window->show(argc, argv);
    return Fl::run();
}

#endif