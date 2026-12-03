#include "TileMap.h"
#include "math/IsoProjection.h"
#include <SDL3/SDL.h>

TileMap::TileMap() {
    // Scatter some water tiles to show off the 3D depth difference.
    // Water tiles are intentionally shorter (less depth) so they look sunken.
    m_tiles[2][3].type = TileType::Water;
    m_tiles[2][4].type = TileType::Water;
    m_tiles[3][3].type = TileType::Water;
    m_tiles[3][4].type = TileType::Water;
}

// Draws a single 3D box tile at a given screen-space center.
//
// A 3D isometric tile has three visible faces:
//
//          T              <- top vertex of diamond
//         /|\
//        / | \
//       /  |  \
//      L   |   R          <- left / right vertices
//       \  |  /
//        \ | /
//         \|/
//          B              <- bottom vertex (shared corner of both side faces)
//          |
//     L+d  |  R+d         <- side faces drop straight down by TILE_DEPTH pixels
//          |
//         B+d
//
// Draw order matters: left and right faces first, top face last.
// The top face paints over the seam where the sides meet, giving a clean edge.
static void drawBox(SDL_Renderer* r, Vec2 center,
                    SDL_FColor topColor, SDL_FColor leftColor, SDL_FColor rightColor,
                    float depth)
{
    const float hw = Iso::TILE_W * 0.5f;   // horizontal half-width of the diamond
    const float hh = Iso::TILE_H * 0.5f;   // vertical half-height of the diamond

    // The four corners of the top diamond face
    const SDL_FPoint T = {center.x,      center.y - hh};   // top
    const SDL_FPoint R = {center.x + hw, center.y};         // right
    const SDL_FPoint B = {center.x,      center.y + hh};    // bottom
    const SDL_FPoint L = {center.x - hw, center.y};         // left

    // Triangle index pattern to split any quad into two triangles:
    //   (0,1,2) and (0,2,3)
    const int idx[] = {0, 1, 2, 0, 2, 3};

    // --- Left face ---
    // Vertices: L -> B -> B_bottom -> L_bottom  (going clockwise)
    // This is the shadow/dark face — represents the side lit least by the sun.
    {
        SDL_Vertex v[4] = {
            {.position = L,                           .color = leftColor},
            {.position = B,                           .color = leftColor},
            {.position = {B.x, B.y + depth},         .color = leftColor},
            {.position = {L.x, L.y + depth},         .color = leftColor},
        };
        SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
    }

    // --- Right face ---
    // Vertices: R -> B -> B_bottom -> R_bottom
    // Medium brightness — partially lit.
    {
        SDL_Vertex v[4] = {
            {.position = R,                           .color = rightColor},
            {.position = B,                           .color = rightColor},
            {.position = {B.x, B.y + depth},         .color = rightColor},
            {.position = {R.x, R.y + depth},         .color = rightColor},
        };
        SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
    }

    // --- Top face ---
    // Drawn last so it cleanly covers the top edges of both side faces.
    // Brightest face — directly facing the light source.
    {
        SDL_Vertex v[4] = {
            {.position = T, .color = topColor},
            {.position = R, .color = topColor},
            {.position = B, .color = topColor},
            {.position = L, .color = topColor},
        };
        SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
    }
}

void TileMap::render(SDL_Renderer* r, Vec2 offset) const {
    // Tiles are drawn back-to-front (painter's algorithm).
    // Row-major y→x order ensures tiles closer to the camera
    // correctly overdraw the sides of tiles further away.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Vec2 center = Iso::worldToScreen({(float)x, (float)y}) + offset;

            bool  water   = (m_tiles[y][x].type == TileType::Water);

            // Checkerboard shading: alternating tiles get a slightly different
            // shade so the grid is readable even without outlines.
            bool  lighter = ((x + y) % 2 == 0);

            SDL_FColor top, left, right;

            if (water) {
                // Water: blue tones, shallower depth to look sunken
                top   = lighter ? SDL_FColor{0.25f, 0.50f, 0.85f, 1.f}
                                : SDL_FColor{0.20f, 0.43f, 0.75f, 1.f};
                left  = {0.10f, 0.25f, 0.55f, 1.f};  // dark shadow side
                right = {0.15f, 0.35f, 0.65f, 1.f};  // medium lit side
            } else {
                // Grass: green tones
                top   = lighter ? SDL_FColor{0.38f, 0.68f, 0.28f, 1.f}
                                : SDL_FColor{0.33f, 0.60f, 0.23f, 1.f};
                left  = {0.15f, 0.32f, 0.10f, 1.f};  // dark shadow side
                right = {0.25f, 0.48f, 0.17f, 1.f};  // medium lit side
            }

            // Water tiles get half the depth so they appear sunken into the ground.
            float depth = water ? Iso::TILE_DEPTH * 0.5f : Iso::TILE_DEPTH;

            drawBox(r, center, top, left, right, depth);
        }
    }
}
