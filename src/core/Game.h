#pragma once
#include "Window.h"
#include "input/Input.h"
#include "world/TileMap.h"
#include "entity/Character.h"
#include "math/Vec2.h"
#include <SDL3/SDL.h>

class Game {
public:
    bool          init();
    SDL_AppResult iterate();
    SDL_AppResult handleEvent(SDL_Event* event);

private:
    static constexpr int   LOGICAL_W = 640;
    static constexpr int   LOGICAL_H = 360;
    static constexpr float FIXED_DT  = 1.f / 60.f;

    void render();

    Window    m_window;
    Input     m_input;
    TileMap   m_world;
    Character m_character;
    Vec2      m_cameraOffset;

    Uint64 m_prevTicks   = 0;
    float  m_accumulator = 0.f;
};
