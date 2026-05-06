#ifndef SDL_EXAM_TEMPLATE_GAME_APP_H
#define SDL_EXAM_TEMPLATE_GAME_APP_H
#pragma once

#include <vector>
#include <memory>
#include <SDL3/SDL.h>
#include <vector>
class Entity;

class Game
{
public:
    SDL_Window* Window = nullptr;
    SDL_Renderer* Renderer = nullptr;

    int CurrentRound = 1;
    bool HasPlantedThisTurn = false;

    bool GameOver = false;
    bool PlayerWon = false;

    std::vector<SDL_FPoint> WindDirections;
    std::vector<bool> WindUsed;
    std::vector<Entity*> Cells;

    int LastWindIndex = -1;//By GPT

    std::vector<std::unique_ptr<Entity>> Entities;

    Game();
    ~Game();

    bool IsBoardFull();
    void CheckGameEnd();
    void DrawWindUI();//By GPT
    void DrawGameOverUI();
    void Run();
};
#endif //SDL_EXAM_TEMPLATE_GAME_APP_H