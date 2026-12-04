#pragma once

#include <memory>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

#include "Entity.h"

#include "Components.h"

class EntityManager{
    public:
        EntityManager();
        ~EntityManager() = default;

        Entity& CreateEntity(const std::string& id, sf::Vector2f position);
        void AddEntity(Entity* entity);
        void RemoveEntity(const Entity* entity);
        void Clear();
        void Update(sf::RenderWindow &window,sf::View);

        std::vector<Entity*> entities;

    private:
        std::vector<std::unique_ptr<Entity>> ownedEntities;
};
