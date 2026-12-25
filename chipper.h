#include "tehCHIP.h"
#include "tehCOMMONZ.h"
// #include "chipperSDL.h"
#include "chipperNULL.h"
#include "chipperSDL3.h"
#include "chipperFLTK.h"

// SDL_ONLY disables our GUI
// Expect this statement to get more complex if we end up implementing 
//  multiple GUIs.
#ifndef SDL_ONLY
#include "chipperFLTK.h"
#endif

// #include <nfd.h>
#include <iostream>
#include <getopt.h>
#include <sys/stat.h>