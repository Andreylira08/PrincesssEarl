#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>
#include "core/Game.h"

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    (void)argc; (void)argv;
    auto* game = new Game();
    if (!game->init()) {
        delete game;
        return SDL_APP_FAILURE;
    }
    *appstate = game;
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    return static_cast<Game*>(appstate)->iterate();
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    return static_cast<Game*>(appstate)->handleEvent(event);
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    (void)result;
    delete static_cast<Game*>(appstate);
}
