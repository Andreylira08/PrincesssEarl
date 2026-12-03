#include "Game.h"
#include "math/IsoProjection.h"
#include <algorithm>

bool Game::init() {
    if (!m_window.init("PrincesssEarl", LOGICAL_W, LOGICAL_H))
        return false;

    // Compute a camera offset that centers the entire map on screen.
    //
    // The map bounding box in screen space (before any offset) is:
    //   x: [-HEIGHT * TILE_W/2, WIDTH * TILE_W/2]
    //   y: [-TILE_H/2,          (W+H-1)*TILE_H/2 + TILE_H/2 + TILE_DEPTH]
    //
    // TILE_DEPTH is added to the bottom because 3D tiles extend downward.
    const float mapScreenW = (TileMap::WIDTH + TileMap::HEIGHT) * Iso::TILE_W * 0.5f;
    const float mapMinY    = -Iso::TILE_H * 0.5f;
    const float mapMaxY    = (TileMap::WIDTH + TileMap::HEIGHT - 1) * Iso::TILE_H * 0.5f
                           +  Iso::TILE_H * 0.5f
                           +  Iso::TILE_DEPTH;   // extra room for tile depth
    const float mapScreenH = mapMaxY - mapMinY;

    m_cameraOffset = {
        (LOGICAL_W - mapScreenW) * 0.5f + (float)TileMap::HEIGHT * Iso::TILE_W * 0.5f,
        (LOGICAL_H - mapScreenH) * 0.5f - mapMinY
    };

    // Start the character in the center of the map
    m_character.setPosition({
        (TileMap::WIDTH  - 1) * 0.5f,
        (TileMap::HEIGHT - 1) * 0.5f
    });

    m_prevTicks = SDL_GetTicks();
    return true;
}

SDL_AppResult Game::iterate() {
    // Fixed-timestep loop:
    // We accumulate real elapsed time and consume it in fixed FIXED_DT chunks.
    // This keeps physics/movement deterministic regardless of frame rate.
    Uint64 now       = SDL_GetTicks();
    float  frameTime = (now - m_prevTicks) / 1000.f;
    m_prevTicks      = now;

    // Cap frame time to 250ms to prevent the "spiral of death"
    // (huge dt spikes when the window is dragged or the system lags)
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

    // Forward every event to Input; it filters out what it cares about
    m_input.processEvent(*event);
    return SDL_APP_CONTINUE;
}

void Game::render() {
    m_window.beginFrame();
    SDL_Renderer* r = m_window.renderer();

    // Draw order: map first (tiles back-to-front), then character on top.
    // For multiple entities later: sort by (pos.x + pos.y) before drawing.
    m_world.render(r, m_cameraOffset);
    m_character.render(r, m_cameraOffset);

    m_window.endFrame();
}
