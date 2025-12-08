#pragma once
#include <SDL2/SDL.h>

extern SDL_Window* sdl_window;
extern SDL_GLContext sdl_gl_context;

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

void sdl_setup_window(const char* label);

void application_loop();

void application_terminate();
