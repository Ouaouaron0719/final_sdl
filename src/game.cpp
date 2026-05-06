#include "game.h"
#include "entity.h"

Game::Game()
{
    SDL_Init(SDL_INIT_VIDEO);

    Window = SDL_CreateWindow("les Pissenlits VS le Vent", 800, 600, 0);
    Renderer = SDL_CreateRenderer(Window, nullptr);
    SDL_SetRenderVSync(Renderer, true);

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