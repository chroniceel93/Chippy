cmake_minimum_required(VERSION 3.25)

project(chippy8)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "-Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "-ggdb -g -O0 -fsanitize=address -fno-omit-frame-pointer")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -s")

# Disable building FLTK support on unsupported platforms
set(SDL_ONLY false)

set(SOURCE_FILES 
    ../chipper.cpp
    tehBUS.cpp
    tehCHIP.cpp
    tehCPUS.cpp
    tehRAMS.cpp
    tehROM.cpp
    tehVIDEO.cpp
    tehAUDIO.cpp
    chipperSDL3.cpp
    chipperFLTK.cpp
)

# 1. Look for a SDL2 package, 2. look for the SDL2 component and 3. fail if none can be found
# find_package(SDL2 REQUIRED CONFIG REQUIRED COMPONENTS SDL2)
# 1. Look for a SDL2 package, 2. Look for the SDL2maincomponent and 3. DO NOT fail when SDL2main is not available
# find_package(SDL2 REQUIRED CONFIG COMPONENTS SDL2main)
# And again for SDL3
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)

# Built off of examples taken from CMake docs.

find_package(FLTK)
if(NOT FLTK_FOUND )
    set(SDL_ONLY TRUE)
else()
    # We need pkg-config to find Cairo.
    find_package(PkgConfig REQUIRED)
    # FLTK needs cairo linked, or it fails to compile.
    pkg_search_module(CAIRO REQUIRED IMPORTED_TARGET cairo)
    if(FLTK_FOUND AND NOT TARGET fltk::fltk)
        add_library(fltk::fltk INTERFACE IMPORTED)
        set_target_properties(
            fltk::fltk
            PROPERTIES
                INTERFACE_INCLUDE_DIRECTORIES "${FLTK_INCLUDE_DIR}"
                INTERFACE_LINK_LIBRARIES "${FLTK_LIBRARIES}"
        )
    endif()
endif()

add_executable(chippy8 ${SOURCE_FILES})

# TODO: Handle other platforms
# IF (CMAKE_SYSTEM_NAME STREQUAL "Windows")
#     add_custom_target (BuildNFDLib ALL
#         COMMAND make -C ${CMAKE_CURRENT_SOURCE_DIR}/lib/nfd/build/gmake_windows/
#     )
# ELSEIF (CMAKE_SYSTEM_NAME STREQUAL "Darwin") 
#     add_custom_target (BuildNFDLib ALL
#         COMMAND make -C ${CMAKE_CURRENT_SOURCE_DIR}/lib/nfd/build/gmake_macosx/
#     )
#     find_library(COCOA_LIBRARY Cocoa REQUIRED)
#     SET(SYSTEM_LIBS
#         ${COCOA_LIBRARY}
#     )
# ELSE ()
#     add_custom_target (BuildNFDLib ALL
#         COMMAND make -C ${CMAKE_CURRENT_SOURCE_DIR}/lib/nfd/build/gmake_linux_zenity/
#     )
# ENDIF()

# SDL2::SDL2main is required for windows GUI stuff. It may, or may not exist depending on system.
# `
if (SDL_ONLY)
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 ${SYSTEM_LIBS})
else()
    target_link_libraries(
        ${PROJECT_NAME}
        PRIVATE
        SDL3::SDL3
        fltk::fltk
        PkgConfig::CAIRO
        ${SYSTEM_LIBS}
    )
endif()
