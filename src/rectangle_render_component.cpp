//
// Created by yifan on 5/5/2026.
//
#include "rectangle_render_component.h"

#include "game.h"
#include "entity.h"
#include "transform_component.h"

void RectangleRenderComponent::Draw(Game* game, Entity* owner)
{
    auto* transform = owner->GetComponent<TransformComponent>();

    if (!transform)
        return;

    SDL_SetRenderDrawColor(
        game->Renderer,
        Color.r,
        Color.g,
        Color.b,
        Color.a
    );

    if (Filled)
        SDL_RenderFillRect(game->Renderer, &transform->Rect);
    else
        SDL_RenderRect(game->Renderer, &transform->Rect);
}