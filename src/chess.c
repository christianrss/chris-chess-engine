#include "chess.h"
#include <stdio.h>
#include <glad/glad.h>
#include "types.h"

SDL_Window* sdl_window;
SDL_GLContext sdl_gl_context;

static void sdl_assert_msg(bool8 cond, const char* errmsg) {
    if (!cond) {
        printf("%s | SDL_Error: %s\n", errmsg, SDL_GetError());
        exit(exit_failure);
    }
}

void sdl_setup_window(const char* label) {

    sdl_assert_msg(SDL_Init(SDL_INIT_EVERYTHING) == 0, "Failed to initialize SDL");
    sdl_assert_msg(SDL_GL_LoadLibrary(NULL) == 0, "Failed to load default OpenGL Library");

    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, true) == 0, "Hardware rendering is not supported.\n");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4) == 0, "Failed to set opengl major version.");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5) == 0, "Failed to set opengl minor version.");

    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, true) == 0, "Can not use double buffering.");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24) == 0, "Failed to depth buffer size.");

    sdl_window = SDL_CreateWindow(label, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);

    sdl_assert_msg(sdl_window != NULL, "Failed to create SDL window.");

    sdl_gl_context = SDL_GL_CreateContext(sdl_window);
    sdl_assert_msg(sdl_gl_context != NULL, "Failed to create GL context");

    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);

    printf("OpenGL Vendor:%s\n", glGetString(GL_VENDOR));
    printf("OpenGL renderer:%s\n", glGetString(GL_RENDERER));
    printf("OpenGL version:%s\n", glGetString(GL_VERSION));

    //sdl_assert_msg(SDL_GL_SetSwapInterval(true) == 0, "Vsync not supported.");

    int width, height;
    SDL_GetWindowSize(sdl_window, &width, &height);
    glViewport(0, 0, width, height);

    if (!sdl_window) {
        printf("Failed to create window\n");
        exit(exit_failure);
    }
}

void application_loop() {
    SDL_Event e;
    bool8 quit = false;
    while (!quit) {
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.2f, 0.3, 0.8f, 1.0f);
        SDL_GL_SwapWindow(sdl_window);
        while(SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }
    }

}

void application_terminate() {
    SDL_DestroyWindow(sdl_window);

    SDL_Quit();
}
