#pragma once

union SDL_Event;

struct ActionState {
    bool up    = false;
    bool down  = false;
    bool left  = false;
    bool right = false;
};

class Input {
public:
    void processEvent(const SDL_Event& e);
    const ActionState& state() const { return m_state; }

private:
    ActionState m_state;

    float m_touchStartX = 0.f;
    float m_touchStartY = 0.f;
    bool  m_touching    = false;
};
