#pragma once
#include <cstdint>

enum class TileType : uint8_t { Grass, Water };

struct Tile {
    TileType type = TileType::Grass;
};
