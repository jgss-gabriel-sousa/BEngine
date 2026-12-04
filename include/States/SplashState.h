#pragma once

#include <SFML/Graphics.hpp>
#include "State.h"
#include "Engine.h"
#include "Entity.h"

class SplashState : public State{
public:
    SplashState(GameDataRef data);
    ~SplashState() override;

    void Init() override;

    void HandleInput() override;
    void Update(float dt) override;
    void Draw(float dt) override;

private:
    GameDataRef data;
    Entity* entity = nullptr;
    Entity* entity2 = nullptr;
};
