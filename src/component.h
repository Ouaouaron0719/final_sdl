#ifndef SDL_EXAM_TEMPLATE_COMPONENT_H
#define SDL_EXAM_TEMPLATE_COMPONENT_H
#pragma once
#include <SDL3/SDL.h>

class Game;
class Entity;

class Component
{
public:
    virtual ~Component() = default;

    virtual void Update(Game*, Entity*, float) {}
    virtual void Draw(Game*, Entity*) {}
    virtual void HandleEvent(Game*, Entity*, const SDL_Event&) {}
};
#endif //SDL_EXAM_TEMPLATE_COMPONENT_H