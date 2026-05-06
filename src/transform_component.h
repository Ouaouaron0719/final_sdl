//
// Created by yifan on 5/5/2026.
//

#ifndef SDLEXAMTEMPLATE_TRANSFORM_COMPONENT_H
#define SDLEXAMTEMPLATE_TRANSFORM_COMPONENT_H
#pragma once
#include "component.h"
#include <SDL3/SDL.h>//Suggested by GPT

class TransformComponent : public Component
{
public:
    SDL_FRect Rect;

    TransformComponent(float x, float y, float w, float h)
        : Rect{ x, y, w, h }
    {}
};
#endif //SDLEXAMTEMPLATE_TRANSFORM_COMPONENT_H