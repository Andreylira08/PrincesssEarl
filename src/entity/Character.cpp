#include "Character.h"
#include "math/IsoProjection.h"
#include "world/TileMap.h"
#include <SDL3/SDL.h>
#include <algorithm>

Character::Character()
    : m_entity{{0.f, 0.f}}
{}

void Character::setPosition(Vec2 p) {
    m_entity.position = p;
}

void Character::update(float dt, const ActionState& a) {
    Vec2& p = m_entity.position;

    // Arrow/WASD keys map to isometric diagonal directions.
    // Moving +X in world space → character moves right-and-down on screen (NE face).
    // Moving +Y in world space → character moves left-and-down on screen (NW face).
    if (a.right) p.x += SPEED * dt;
    if (a.left)  p.x -= SPEED * dt;
    if (a.down)  p.y += SPEED * dt;
    if (a.up)    p.y -= SPEED * dt;

    // Keep the character inside the map boundaries
    p.x = std::clamp(p.x, 0.f, (float)(TileMap::WIDTH  - 1));
    p.y = std::clamp(p.y, 0.f, (float)(TileMap::HEIGHT - 1));
}

void Character::render(SDL_Renderer* r, Vec2 offset) const {
    // Convert world position to the screen-space ground point.
    // This is the center of the tile face the character stands on.
    Vec2 ground = Iso::worldToScreen(m_entity.position) + offset;

    // --- Character geometry constants ---
    // These define the size of the placeholder 3D box.
    // When you replace this with a real sprite/model, delete everything below
    // and call your Sprite or Model draw function instead.

    // Half-extents of the character's top diamond (smaller than a tile)
    static constexpr float CHR_HW    = 10.f;   // horizontal half-width
    static constexpr float CHR_HH    =  5.f;   // vertical half-height of diamond
    // How tall the character's body appears on screen (the side face height)
    static constexpr float CHR_DEPTH = 22.f;

    // The top diamond of the character sits CHR_DEPTH pixels above the ground point.
    // This makes the character appear to stand ON TOP of the tile, not float over it.
    const float topCenterY = ground.y - CHR_DEPTH;

    // Top face diamond vertices
    const SDL_FPoint T = {ground.x,          topCenterY - CHR_HH};
    const SDL_FPoint R = {ground.x + CHR_HW, topCenterY};
    const SDL_FPoint B = {ground.x,          topCenterY + CHR_HH};
    const SDL_FPoint L = {ground.x - CHR_HW, topCenterY};

    // Triangle index pattern for quads (two triangles per face)
    const int idx[] = {0, 1, 2, 0, 2, 3};

    // Red color palette — three faces with different brightness
    static constexpr SDL_FColor TOP   = {0.90f, 0.30f, 0.30f, 1.f}; // bright red (top)
    static constexpr SDL_FColor LEFT  = {0.45f, 0.08f, 0.08f, 1.f}; // dark red (shadow)
    static constexpr SDL_FColor RIGHT = {0.70f, 0.18f, 0.18f, 1.f}; // medium red (lit)

    // --- Left face ---
    // Runs from the left and bottom vertices of the top diamond
    // straight down to the ground level.
    {
        SDL_Vertex v[4] = {
            {.position = L,                                .color = LEFT},
            {.position = B,                                .color = LEFT},
            {.position = {B.x, B.y + CHR_DEPTH},          .color = LEFT},
            {.position = {L.x, L.y + CHR_DEPTH},          .color = LEFT},
        };
        SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
    }

    // --- Right face ---
    {
        SDL_Vertex v[4] = {
            {.position = R,                                .color = RIGHT},
            {.position = B,                                .color = RIGHT},
            {.position = {B.x, B.y + CHR_DEPTH},          .color = RIGHT},
            {.position = {R.x, R.y + CHR_DEPTH},          .color = RIGHT},
        };
        SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
    }

    // --- Top face --- (drawn last to cover the seam between side faces)
    {
        SDL_Vertex v[4] = {
            {.position = T, .color = TOP},
            {.position = R, .color = TOP},
            {.position = B, .color = TOP},
            {.position = L, .color = TOP},
        };
        SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
    }
}
