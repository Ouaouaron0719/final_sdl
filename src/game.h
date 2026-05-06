#ifndef SDL_EXAM_TEMPLATE_GAME_APP_H
#define SDL_EXAM_TEMPLATE_GAME_APP_H
#pragma once

#include <vector>
#include <memory>
#include <SDL3/SDL.h>

class Entity;

class Game
{
public:
    SDL_Window* Window = nullptr;
    SDL_Renderer* Renderer = nullptr;
    int CurrentRound = 1;
    bool HasPlantedThisTurn = false;

    std::vector<std::unique_ptr<Entity>> Entities;

    Game();
    ~Game();

    void Run();
};
#endif //SDL_EXAM_TEMPLATE_GAME_APP_H