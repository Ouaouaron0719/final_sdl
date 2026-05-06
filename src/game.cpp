#include "game.h"
#include "entity.h"
#include "transform_component.h"
#include "rectangle_render_component.h"
#include "cell_component.h"

#include <memory>
Game::Game()
{
    SDL_Init(SDL_INIT_VIDEO);

    Window = SDL_CreateWindow("les Pissenlits VS le Vent", 800, 600, 0);
    Renderer = SDL_CreateRenderer(Window, nullptr);
    SDL_SetRenderVSync(Renderer, true);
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
                if (e.key.key == SDLK_SPACE)
                {
                    if (HasPlantedThisTurn)
                    {
                        HasPlantedThisTurn = false;
                        CurrentRound++;

                        SDL_Log("Round: %d", CurrentRound);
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

        SDL_RenderPresent(Renderer);
    }
}