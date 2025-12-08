#include <stdio.h>
#include <SDL2/SDL.h>
#include <glad/glad.h>

#define false 0
#define true 1
#define exit_failure 1
#define exit_success 0
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
typedef unsigned char bool8;

void sdl_assert_msg(bool8 cond, const char* errmsg) {
    if (!cond) {
        printf("%s | SDL_Error: %s\n", errmsg, SDL_GetError());
        exit(exit_failure);
    }
}

int main() {
    sdl_assert_msg(SDL_Init(SDL_INIT_EVERYTHING) == 0, "Failed to initialize SDL");
    sdl_assert_msg(SDL_GL_LoadLibrary(NULL) == 0, "Failed to load default OpenGL Library");

    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, true) == 0, "Hardware rendering is not supported.\n");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4) == 0, "Failed to set opengl major version.");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5) == 0, "Failed to set opengl minor version.");

    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, true) == 0, "Can not use double buffering.");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24) == 0, "Failed to depth buffer size.");


    SDL_Window* window = SDL_CreateWindow("Chris Chess", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);

    sdl_assert_msg(window != NULL, "Failed to create SDL window.");

    SDL_GLContext context = SDL_GL_CreateContext(window);
    sdl_assert_msg(context != NULL, "Failed to create GL context");

    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);

    printf("OpenGL Vendor:%s\n", glGetString(GL_VENDOR));
    printf("OpenGL renderer:%s\n", glGetString(GL_RENDERER));
    printf("OpenGL version:%s\n", glGetString(GL_VERSION));

    //sdl_assert_msg(SDL_GL_SetSwapInterval(true) == 0, "Vsync not supported.");

    int width, height;
    SDL_GetWindowSize(window, &width, &height);
    glViewport(0, 0, width, height);

    if (!window) {
        printf("Failed to create window\n");
        return 1;
    }

    SDL_Event e;
    bool8 quit = false;
    while (!quit) {
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.2f, 0.3, 0.8f, 1.0f);
        SDL_GL_SwapWindow(window);
        while(SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }
    }

    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}