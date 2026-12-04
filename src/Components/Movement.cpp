#include "Components.h"
#include <exception>

void Movement(Entity* entity, std::string argument){
    std::string keys;
    float movSpeed = 0.0f;

    auto leftKey = sf::Keyboard::A;
    auto rightKey = sf::Keyboard::D;
    auto upKey = sf::Keyboard::W;
    auto downKey = sf::Keyboard::S;

    try{
        keys = argument.substr(0,argument.find("|"));
        movSpeed = static_cast<float>(std::stod(argument.substr(argument.find("|")+1)));
    }
    catch(const std::exception&){
        LogPush("exception in \"Movement Component\" argument");
        movSpeed = 0.0f;
        keys = "";
    }

    if(keys == "arrows"){
        leftKey = sf::Keyboard::Left;
        rightKey = sf::Keyboard::Right;
        upKey = sf::Keyboard::Up;
        downKey = sf::Keyboard::Down;
    }
    else if(keys == "wasd"){
        leftKey = sf::Keyboard::A;
        rightKey = sf::Keyboard::D;
        upKey = sf::Keyboard::W;
        downKey = sf::Keyboard::S;
    }

    if(sf::Keyboard::isKeyPressed(leftKey)){
        entity->SetVelocity(entity->GetVelocity().x-movSpeed,entity->GetVelocity().y);
    }
    if(sf::Keyboard::isKeyPressed(rightKey)){
        entity->SetVelocity(entity->GetVelocity().x+movSpeed,entity->GetVelocity().y);
    }
    if(sf::Keyboard::isKeyPressed(upKey)){
        entity->SetVelocity(entity->GetVelocity().x,entity->GetVelocity().y-movSpeed);
    }
    if(sf::Keyboard::isKeyPressed(downKey)){
        entity->SetVelocity(entity->GetVelocity().x,entity->GetVelocity().y+movSpeed);
    }
}
