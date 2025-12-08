#pragma once
#include <SDL2/SDL.h>
#include "types.h"
#include <glad/glad.h>

extern SDL_Window* sdl_window;
extern SDL_GLContext sdl_gl_context;

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

void sdl_setup_window(const char* label);

void application_loop();

void application_terminate();

typedef struct {
    u32 id;
} opengl_shader;

opengl_shader opengl_shader_create(const char* vertex_path, const char* fragment_path);

void opengl_shader_bind(opengl_shader shader);

void opengl_shader_unbind();
