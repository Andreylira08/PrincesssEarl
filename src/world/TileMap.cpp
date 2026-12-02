#include "TileMap.h"
#include "math/IsoProjection.h"
#include <SDL3/SDL.h>

TileMap::TileMap() {
    m_tiles[2][3].type = TileType::Water;
    m_tiles[2][4].type = TileType::Water;
    m_tiles[3][3].type = TileType::Water;
    m_tiles[3][4].type = TileType::Water;
}

void TileMap::render(SDL_Renderer* r, Vec2 offset) const {
    static constexpr SDL_FColor GRASS_LIGHT = {0.38f, 0.68f, 0.28f, 1.f};
    static constexpr SDL_FColor GRASS_DARK  = {0.33f, 0.60f, 0.23f, 1.f};
    static constexpr SDL_FColor WATER_LIGHT = {0.22f, 0.45f, 0.80f, 1.f};
    static constexpr SDL_FColor WATER_DARK  = {0.18f, 0.38f, 0.70f, 1.f};

    const float hw = Iso::TILE_W * 0.5f;
    const float hh = Iso::TILE_H * 0.5f;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Vec2 center = Iso::worldToScreen({(float)x, (float)y}) + offset;

            bool  water   = (m_tiles[y][x].type == TileType::Water);
            bool  checker = ((x + y) % 2 == 0);
            SDL_FColor col = water
                ? (checker ? WATER_LIGHT : WATER_DARK)
                : (checker ? GRASS_LIGHT : GRASS_DARK);

            SDL_Vertex verts[4] = {
                {.position = {center.x,      center.y - hh}, .color = col, .tex_coord = {}},
                {.position = {center.x + hw, center.y},      .color = col, .tex_coord = {}},
                {.position = {center.x,      center.y + hh}, .color = col, .tex_coord = {}},
                {.position = {center.x - hw, center.y},      .color = col, .tex_coord = {}},
            };
            int indices[] = {0, 1, 2, 0, 2, 3};
            SDL_RenderGeometry(r, nullptr, verts, 4, indices, 6);

            SDL_SetRenderDrawColor(r, 0, 0, 0, 60);
            SDL_RenderLine(r, verts[0].position.x, verts[0].position.y,
                              verts[1].position.x, verts[1].position.y);
            SDL_RenderLine(r, verts[1].position.x, verts[1].position.y,
                              verts[2].position.x, verts[2].position.y);
            SDL_RenderLine(r, verts[2].position.x, verts[2].position.y,
                              verts[3].position.x, verts[3].position.y);
            SDL_RenderLine(r, verts[3].position.x, verts[3].position.y,
                              verts[0].position.x, verts[0].position.y);
        }
    }
}
