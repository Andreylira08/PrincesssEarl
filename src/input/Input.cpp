#include "Input.h"
#include <SDL3/SDL.h>

void Input::processEvent(const SDL_Event& e) {
    switch (e.type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP: {
        bool pressed = (e.type == SDL_EVENT_KEY_DOWN);
        switch (e.key.scancode) {
        case SDL_SCANCODE_W: case SDL_SCANCODE_UP:    m_state.up    = pressed; break;
        case SDL_SCANCODE_S: case SDL_SCANCODE_DOWN:  m_state.down  = pressed; break;
        case SDL_SCANCODE_A: case SDL_SCANCODE_LEFT:  m_state.left  = pressed; break;
        case SDL_SCANCODE_D: case SDL_SCANCODE_RIGHT: m_state.right = pressed; break;
        default: break;
        }
        break;
    }
    case SDL_EVENT_FINGER_DOWN:
        m_touching    = true;
        m_touchStartX = e.tfinger.x;
        m_touchStartY = e.tfinger.y;
        break;

    case SDL_EVENT_FINGER_MOTION: {
        if (!m_touching) break;
        static constexpr float DEAD = 0.05f;
        float dx = e.tfinger.x - m_touchStartX;
        float dy = e.tfinger.y - m_touchStartY;
        m_state.right = dx >  DEAD;
        m_state.left  = dx < -DEAD;
        m_state.down  = dy >  DEAD;
        m_state.up    = dy < -DEAD;
        break;
    }
    case SDL_EVENT_FINGER_UP:
        m_touching = false;
        m_state    = {};
        break;

    default:
        break;
    }
}
