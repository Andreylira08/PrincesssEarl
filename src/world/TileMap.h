#pragma once
#include "Tile.h"
#include "math/Vec2.h"

struct SDL_Renderer;

class TileMap {
public:
    static constexpr int WIDTH  = 10;
    static constexpr int HEIGHT = 10;

    TileMap();
    void render(SDL_Renderer* r, Vec2 cameraOffset) const;

private:
    Tile m_tiles[HEIGHT][WIDTH];
};
