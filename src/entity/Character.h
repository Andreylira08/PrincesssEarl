#pragma once
#include "Entity.h"
#include "input/Input.h"

struct SDL_Renderer;

class Character {
public:
    Character();

    void setPosition(Vec2 p);
    void update(float dt, const ActionState& actions);
    void render(SDL_Renderer* r, Vec2 cameraOffset) const;

    Vec2 position() const { return m_entity.position; }

private:
    static constexpr float SPEED = 4.f;

    Entity m_entity;
};
