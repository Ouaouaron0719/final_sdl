#include "game.h"
#include "entity.h"
#include "transform_component.h"
#include "rectangle_render_component.h"
#include "cell_component.h"

#include <memory>
#include <cstdlib>//by GPT
Game::Game()
{
    SDL_Init(SDL_INIT_VIDEO);

    Window = SDL_CreateWindow("les Pissenlits VS le Vent", 800, 600, 0);
    Renderer = SDL_CreateRenderer(Window, nullptr);
    SDL_SetRenderVSync(Renderer, true);
    WindDirections = {
        {0, -1},
        {1, -1},
        {1, 0},
        {1, 1},
        {0, 1},
        {-1, 1},
        {-1, 0},
        {-1, -1}
    };

    WindUsed = std::vector<bool>(8, false);
    const float cellSize = 70.f;
    const float gap = 5.f;

    const float boardWidth = 5 * cellSize + 4 * gap;
    const float startX = 800.f / 2.f - boardWidth / 2.f;
    const float startY = 100.f;

    for (int row = 0; row < 5; ++row)
    {
        for (int col = 0; col < 5; ++col)
        {
            auto cell = std::make_unique<Entity>();

            float x = startX + col * (cellSize + gap);
            float y = startY + row * (cellSize + gap);

            cell->AddComponent<TransformComponent>(x, y, cellSize, cellSize);
            cell->AddComponent<RectangleRenderComponent>(
                SDL_Color{240, 240, 240, 255},
                true
            );
            cell->AddComponent<CellComponent>(row, col);
            Cells.push_back(cell.get());
            Entities.push_back(std::move(cell));
        }
    }
}

Game::~Game()
{
    SDL_DestroyRenderer(Renderer);
    SDL_DestroyWindow(Window);
    SDL_Quit();
}
int GetRandomWindIndex(std::vector<bool>& WindUsed)
{
    std::vector<int> available;

    for (int i = 0; i < 8; ++i)
    {
        if (!WindUsed[i])
            available.push_back(i);
    }

    if (available.empty())
        return -1;

    return available[rand() % available.size()];
}
void ApplyWind(
    std::vector<Entity*>& Cells,
    std::vector<SDL_FPoint>& WindDirections,
    int windIndex
)
{
    SDL_FPoint dir = WindDirections[windIndex];

    for (auto* cell : Cells)
    {
        auto* cellComp = cell->GetComponent<CellComponent>();
        auto* transform = cell->GetComponent<TransformComponent>();

        if (!cellComp || !transform)
            continue;

        if (cellComp->State != CellState::Flowered)
            continue;

        float x = transform->Rect.x;
        float y = transform->Rect.y;

        while (true)
        {
            x += dir.x * (70.f + 5.f);
            y += dir.y * (70.f + 5.f);

            bool found = false;

            for (auto* target : Cells)
            {
                auto* tTrans = target->GetComponent<TransformComponent>();
                auto* tCell = target->GetComponent<CellComponent>();

                if (!tTrans || !tCell)
                    continue;

                if (abs(tTrans->Rect.x - x) < 1.f &&
                    abs(tTrans->Rect.y - y) < 1.f)
                {
                    if (tCell->State == CellState::Unplanted)
                    {
                        tCell->SetState(target, CellState::Seeded);
                    }

                    found = true;
                    break;
                }
            }

            if (!found)
                break;
        }
    }
}
bool Game::IsBoardFull()
{
    for (auto* cell : Cells)
    {
        auto* cellComp = cell->GetComponent<CellComponent>();

        if (!cellComp)
            continue;

        if (cellComp->State == CellState::Unplanted)
        {
            return false;
        }
    }

    return true;
}

void Game::CheckGameEnd()
{
    if (CurrentRound <= 7)
        return;

    GameOver = true;
    PlayerWon = IsBoardFull();

    if (PlayerWon)
    {
        SDL_Log("Victory!");
    }
    else
    {
        SDL_Log("Defeat!");
    }
}
void Game::DrawWindUI()//By GPT
{
    const float startX = 650.f;
    const float startY = 100.f;
    const float spacing = 50.f;
    const float arrowSize = 18.f;

    for (int i = 0; i < 8; ++i)
    {
        float centerX = startX;
        float centerY = startY + i * spacing;

        if (i == LastWindIndex)
        {
            SDL_SetRenderDrawColor(Renderer, 255, 220, 50, 255);
        }
        else if (WindUsed[i])
        {
            SDL_SetRenderDrawColor(Renderer, 70, 70, 70, 255);
        }
        else
        {
            SDL_SetRenderDrawColor(Renderer, 230, 230, 230, 255);
        }

        SDL_FPoint dir = WindDirections[i];

        float endX = centerX + dir.x * arrowSize;
        float endY = centerY + dir.y * arrowSize;

        SDL_RenderLine(Renderer, centerX, centerY, endX, endY);

        SDL_FRect box{
            centerX - 15.f,
            centerY - 15.f,
            30.f,
            30.f
        };

        SDL_RenderRect(Renderer, &box);
    }
}
void Game::DrawGameOverUI()
{
    if (!GameOver)
        return;

    SDL_FRect panel{
        250.f,
        220.f,
        300.f,
        120.f
    };

    if (PlayerWon)
    {
        SDL_SetRenderDrawColor(Renderer, 40, 180, 80, 230);
    }
    else
    {
        SDL_SetRenderDrawColor(Renderer, 180, 50, 50, 230);
    }

    SDL_RenderFillRect(Renderer, &panel);

    SDL_SetRenderDrawColor(Renderer, 255, 255, 255, 255);
    SDL_RenderRect(Renderer, &panel);
}
void Game::Run()
{
    bool running = true;
    uint64_t last = SDL_GetPerformanceCounter();

    while (running)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_EVENT_QUIT)
                running = false;
            if (e.type == SDL_EVENT_KEY_DOWN)
            {
                if (e.key.key == SDLK_SPACE && !GameOver)
                {
                    if (HasPlantedThisTurn)
                    {
                        HasPlantedThisTurn = false;
                        int wind = GetRandomWindIndex(WindUsed);

                        if (wind != -1)
                        {
                            ApplyWind(Cells, WindDirections, wind);
                            WindUsed[wind] = true;
                            LastWindIndex = wind;//By GPT

                            SDL_Log("Wind: %d", wind);
                        }
                        CurrentRound++;
                        CheckGameEnd();

                        //SDL_Log("Round: %d", CurrentRound);
                    }
                }
            }
            for (auto& ent : Entities)
                if (ent->Alive)
                    ent->HandleEvent(this, e);
        }

        uint64_t now = SDL_GetPerformanceCounter();
        float dt = (float)(now - last) / (float)SDL_GetPerformanceFrequency();
        last = now;

        SDL_SetRenderDrawColor(Renderer, 20, 20, 40, 255);
        SDL_RenderClear(Renderer);

        for (auto& ent : Entities)
            if (ent->Alive)
                ent->Update(this, dt);

        for (auto& ent : Entities)
            if (ent->Alive)
                ent->Draw(this);
        DrawWindUI();
        DrawGameOverUI();
        SDL_RenderPresent(Renderer);
    }
}