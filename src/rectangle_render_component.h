//
// Created by yifan on 5/5/2026.
//

#ifndef SDLEXAMTEMPLATE_RECTANGLE_RENDER_COMPONENT_H
#define SDLEXAMTEMPLATE_RECTANGLE_RENDER_COMPONENT_H
#pragma once

#include "component.h"
#include <SDL3/SDL.h>

class RectangleRenderComponent : public Component
{
public:
    SDL_Color Color;
    bool Filled;

    RectangleRenderComponent(SDL_Color color, bool filled = true)
    {
        Color = color;
        Filled = filled;
    }

    void Draw(Game* game, Entity* owner) override;
};

#endif //SDLEXAMTEMPLATE_RECTANGLE_RENDER_COMPONENT_H