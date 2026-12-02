#include "Game.h"
#include "math/IsoProjection.h"
#include <algorithm>

bool Game::init() {
    if (!m_window.init("PrincesssEarl", LOGICAL_W, LOGICAL_H))
        return false;

    const float mapScreenW = (TileMap::WIDTH + TileMap::HEIGHT) * Iso::TILE_W * 0.5f;
    const float mapMinY    = -Iso::TILE_H * 0.5f;
    const float mapMaxY    = (TileMap::WIDTH + TileMap::HEIGHT - 1) * Iso::TILE_H * 0.5f
                           + Iso::TILE_H * 0.5f;
    const float mapScreenH = mapMaxY - mapMinY;

    m_cameraOffset = {
        (LOGICAL_W - mapScreenW) * 0.5f + (float)TileMap::HEIGHT * Iso::TILE_W * 0.5f,
        (LOGICAL_H - mapScreenH) * 0.5f - mapMinY
    };

    m_character.setPosition({
        (TileMap::WIDTH  - 1) * 0.5f,
        (TileMap::HEIGHT - 1) * 0.5f
    });

    m_prevTicks = SDL_GetTicks();
    return true;
}

SDL_AppResult Game::iterate() {
    Uint64 now       = SDL_GetTicks();
    float  frameTime = (now - m_prevTicks) / 1000.f;
    m_prevTicks      = now;

    m_accumulator += std::min(frameTime, 0.25f);

    while (m_accumulator >= FIXED_DT) {
        m_character.update(FIXED_DT, m_input.state());
        m_accumulator -= FIXED_DT;
    }

    render();
    return SDL_APP_CONTINUE;
}

SDL_AppResult Game::handleEvent(SDL_Event* event) {
    if (event->type == SDL_EVENT_QUIT)
        return SDL_APP_SUCCESS;

    m_input.processEvent(*event);
    return SDL_APP_CONTINUE;
}

void Game::render() {
    m_window.beginFrame();
    SDL_Renderer* r = m_window.renderer();
    m_world.render(r, m_cameraOffset);
    m_character.render(r, m_cameraOffset);
    m_window.endFrame();
}
