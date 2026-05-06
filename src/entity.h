#ifndef SDL_EXAM_TEMPLATE_ENTITY_H
#define SDL_EXAM_TEMPLATE_ENTITY_H
#pragma once
#include <vector>
#include <memory>
#include "component.h"

class Game;

class Entity
{
public:
    bool Alive = true;

    template<typename T, typename... Args>
    T* AddComponent(Args&&... args)
    {
        auto c = std::make_unique<T>(std::forward<Args>(args)...);
        T* raw = c.get();
        Components.push_back(std::move(c));
        return raw;
    }
    template<typename T>
    T* GetComponent()
    {
        for (auto& c : Components)
        {
            if (auto casted = dynamic_cast<T*>(c.get()))
            {
                return casted;
            }
        }

        return nullptr;
    }
    void Update(Game* game, float dt)
    {
        for (auto& c : Components)
            c->Update(game, this, dt);
    }

    void Draw(Game* game)
    {
        for (auto& c : Components)
            c->Draw(game, this);
    }

    void HandleEvent(Game* game, const SDL_Event& e)
    {
        for (auto& c : Components)
            c->HandleEvent(game, this, e);
    }

private:
    std::vector<std::unique_ptr<Component>> Components;
};
#endif //SDL_EXAM_TEMPLATE_ENTITY_H