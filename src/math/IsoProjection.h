#pragma once
#include "Vec2.h"

namespace Iso {

// Width of a tile diamond in screen pixels (tip to tip, horizontal)
inline constexpr float TILE_W = 64.f;

// Height of a tile diamond in screen pixels (tip to tip, vertical)
inline constexpr float TILE_H = 32.f;

// How many pixels the visible side faces of a 3D tile drop below the top face.
// Increase this to make tiles look taller/thicker.
inline constexpr float TILE_DEPTH = 16.f;

// Converts a world (tile) coordinate to a 2D screen position.
// The result is the CENTER of the tile's top diamond face.
//
// Isometric formula:
//   screen_x = (world_x - world_y) * half_tile_width
//   screen_y = (world_x + world_y) * half_tile_height
//
// Moving +X in world space goes right AND down on screen.
// Moving +Y in world space goes left AND down on screen.
inline Vec2 worldToScreen(Vec2 w) {
    return {
        (w.x - w.y) * (TILE_W * 0.5f),
        (w.x + w.y) * (TILE_H * 0.5f)
    };
}

// Inverse of worldToScreen — converts a screen pixel position back to world coords.
// Useful for picking (e.g. touch-to-select a tile).
inline Vec2 screenToWorld(Vec2 s) {
    return {
        (s.x / (TILE_W * 0.5f) + s.y / (TILE_H * 0.5f)) * 0.5f,
        (s.y / (TILE_H * 0.5f) - s.x / (TILE_W * 0.5f)) * 0.5f
    };
}

} // namespace Iso
