#include "EntityManager.h"
#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>

EntityManager::EntityManager(){
    //ctor
}

Entity& EntityManager::CreateEntity(const std::string& id, sf::Vector2f position){
    auto entity = std::make_unique<Entity>(id, position);
    Entity* raw = entity.get();
    ownedEntities.push_back(std::move(entity));
    entities.push_back(raw);
    return *raw;
}

void EntityManager::AddEntity(Entity* entity){
    if(entity != nullptr){
        entities.push_back(entity);
    }
}

void EntityManager::RemoveEntity(const Entity* entity){
    if(entity == nullptr){
        return;
    }

    entities.erase(
        std::remove(entities.begin(), entities.end(), entity),
        entities.end()
    );

    ownedEntities.erase(
        std::remove_if(ownedEntities.begin(), ownedEntities.end(),
            [entity](const std::unique_ptr<Entity>& ptr){
                return ptr.get() == entity;
            }),
        ownedEntities.end()
    );
}

void EntityManager::Clear(){
    entities.clear();
    ownedEntities.clear();
}

void EntityManager::Update(sf::RenderWindow &window,sf::View worldView){
    std::string component,argument;

    for(std::size_t i = 0; i<entities.size(); i++){
        //Update Position
        entities[i]->SetPosition(entities[i]->GetX()+entities[i]->GetVelocity().x,
                                 entities[i]->GetY()+entities[i]->GetVelocity().y);

        entities[i]->SetVelocity((int)(entities[i]->GetVelocity().x/2),
                                 (int)(entities[i]->GetVelocity().y/2));

        //Update Components
        for(std::size_t j = 0; j<entities[i]->components.size(); j++){
            component = entities[i]->components[j].first;
            argument = entities[i]->components[j].second;

            if(component == "gravity"){
                Gravity(entities[i],argument);
            }
            else if(component == "draggable"){
                Draggable(entities[i],argument,window,worldView);
            }
            else if(component == "bullet"){
                Bullet(entities[i],argument);
            }
            else if(component == "debug"){
                Debug(entities[i],argument);
            }
            else if(component == "wrap"){
                Wrap(entities[i],argument,window,worldView);
            }
            else if(component == "rotate"){
                Rotate(entities[i],argument);
            }
            else if(component == "movement"){
                Movement(entities[i],argument);
            }
            else if(component == "snapToGrid"){
                SnapToGrid(entities[i],argument);
            }
            else if(component == "solid"){
                Solid(entities[i],argument,entities);
            }
        }

        //Draw
        window.draw(entities[i]->sprite);
    }
}
