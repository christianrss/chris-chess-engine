#include <stdio.h>
#include <SDL2/SDL.h>

#define false 0
#define true 1
typedef unsigned char bool8;

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Failed to initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Chris Chess", 100, 100, 800, 600, 0);

    if (!window) {
        printf("Failed to create window\n");
        return 1;
    }

    SDL_Event e;
    bool8 quit = false;
    while (!quit) {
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