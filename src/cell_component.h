//
// Created by yifan on 5/5/2026.
//

#ifndef SDLEXAMTEMPLATE_CELL_COMPONENT_H
#define SDLEXAMTEMPLATE_CELL_COMPONENT_H
#pragma once

#include "component.h"

enum class CellState
{
    Unplanted,
    Seeded,
    Flowered
};

class CellComponent : public Component
{
public:
    int Row;
    int Col;
    CellState State = CellState::Unplanted;

    CellComponent(int row, int col);

    void HandleEvent(Game* game, Entity* owner, const SDL_Event& e) override;
    void SetState(Entity* owner, CellState newState);

private:
    bool IsMouseInside(Entity* owner, float mouseX, float mouseY);
};
#endif //SDLEXAMTEMPLATE_CELL_COMPONENT_H