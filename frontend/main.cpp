// Play-mode entry point. For now it only opens an empty window to prove
// SDL is wired up; the emulator will be hooked in during stage 2.
#include <SDL.h>

#include <cstdio>

#include "gb/version.h"

int main(int, char**) {
    constexpr int kScreenWidth = 160;  // Game Boy screen size in pixels
    constexpr int kScreenHeight = 144;
    constexpr int kScale = 4;          // enlarge so it is visible on a modern display

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("gbemu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          kScreenWidth * kScale, kScreenHeight * kScale, 0);
    if (window == nullptr) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    std::printf("gbemu %s - close the window to quit\n", gb::version());

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }
        SDL_Delay(16);  // ~60 updates per second, so the loop doesn't burn a CPU core
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
