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

    if (a.right) p.x += SPEED * dt;
    if (a.left)  p.x -= SPEED * dt;
    if (a.down)  p.y += SPEED * dt;
    if (a.up)    p.y -= SPEED * dt;

    p.x = std::clamp(p.x, 0.f, (float)(TileMap::WIDTH  - 1));
    p.y = std::clamp(p.y, 0.f, (float)(TileMap::HEIGHT - 1));
}

void Character::render(SDL_Renderer* r, Vec2 offset) const {
    Vec2 screen = Iso::worldToScreen(m_entity.position) + offset;

    SDL_FRect body = {screen.x - 6.f, screen.y - 20.f, 12.f, 20.f};
    SDL_SetRenderDrawColor(r, 220, 70, 70, 255);
    SDL_RenderFillRect(r, &body);

    SDL_SetRenderDrawColor(r, 140, 30, 30, 255);
    SDL_RenderRect(r, &body);
}
