#pragma once
#include "Vec2.h"

namespace Iso {

inline constexpr float TILE_W = 64.f;
inline constexpr float TILE_H = 32.f;

inline Vec2 worldToScreen(Vec2 w) {
    return {
        (w.x - w.y) * (TILE_W * 0.5f),
        (w.x + w.y) * (TILE_H * 0.5f)
    };
}

inline Vec2 screenToWorld(Vec2 s) {
    return {
        (s.x / (TILE_W * 0.5f) + s.y / (TILE_H * 0.5f)) * 0.5f,
        (s.y / (TILE_H * 0.5f) - s.x / (TILE_W * 0.5f)) * 0.5f
    };
}

} // namespace Iso
