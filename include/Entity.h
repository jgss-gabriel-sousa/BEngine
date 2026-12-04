#pragma once

#include <string>
#include <utility>
#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>

#include "Log.h"
#include "AssetManager.h"

class Entity{
    public:
        Entity(){};
        Entity(std::string id,sf::Vector2f position);
        ~Entity(){};

        void AddComponent(std::string component,std::string argument);
        void RemoveComponent(std::string component);
        void EditComponent(std::string component,std::string argument);
        void SetTexture(std::string tag,AssetManager& asset);

        void SetPosition(float x,float y);
        void SetSize(float x,float y);
        void SetVelocity(float x,float y);
        void SetColor(sf::Color);

        float GetX(){return sprite.getPosition().x;}
        float GetY(){return sprite.getPosition().y;}
        float GetWidth(){return sprite.getGlobalBounds().width;}
        float GetHeight(){return sprite.getGlobalBounds().height;}
        sf::Vector2f GetVelocity(){GetVelocityAngle();return velocity;}
        std::string GetId(){return id;}
        float GetDrag();
        float GetVelocityAngle();

        std::vector<std::pair<std::string,std::string>> components;
        sf::RectangleShape sprite;
        sf::Clock clock;

    private:
        sf::Vector2f velocity{0.0f, 0.0f};
        int velocityAngle = 0;
        float drag = 0.0f;
        std::string id;
};
