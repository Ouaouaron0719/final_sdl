//
// Created by yifan on 5/5/2026.
//
#include "cell_component.h"

#include "entity.h"
#include "transform_component.h"
#include "rectangle_render_component.h"
#include "game.h"

CellComponent::CellComponent(int row, int col)
{
    Row = row;
    Col = col;
}

void CellComponent::HandleEvent(Game* game, Entity* owner, const SDL_Event& e)
{
    if (game->GameOver)//By GPT
        return;
    if (e.type != SDL_EVENT_MOUSE_BUTTON_DOWN)
        return;

    if (e.button.button != SDL_BUTTON_LEFT)
        return;

    float mouseX = static_cast<float>(e.button.x);
    float mouseY = static_cast<float>(e.button.y);

    if (!IsMouseInside(owner, mouseX, mouseY))
        return;

    if (State == CellState::Unplanted || State == CellState::Seeded)
    {
        if (!game->HasPlantedThisTurn)
        {
            SetState(owner, CellState::Flowered);
            game->HasPlantedThisTurn = true;
        }
    }
}

void CellComponent::SetState(Entity* owner, CellState newState)
{
    State = newState;

    auto* render = owner->GetComponent<RectangleRenderComponent>();

    if (!render)
        return;

    if (State == CellState::Unplanted)
    {
        render->Color = SDL_Color{240, 240, 240, 255};
    }
    else if (State == CellState::Seeded)
    {
        render->Color = SDL_Color{120, 220, 120, 255};
    }
    else if (State == CellState::Flowered)
    {
        render->Color = SDL_Color{20, 120, 40, 255};
    }
}

bool CellComponent::IsMouseInside(Entity* owner, float mouseX, float mouseY)
{
    auto* transform = owner->GetComponent<TransformComponent>();

    if (!transform)
        return false;

    SDL_FRect rect = transform->Rect;

    return mouseX >= rect.x &&
           mouseX <= rect.x + rect.w &&
           mouseY >= rect.y &&
           mouseY <= rect.y + rect.h;
}