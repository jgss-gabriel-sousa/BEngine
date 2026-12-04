#include "Components.h"
#include <cstddef>

void Solid(Entity* entity, std::string argument, const std::vector<Entity*>& entities){
    Entity* otherEntity;

    for(std::size_t i=0; i<entities.size(); i++){
        otherEntity = entities[i];

        if(otherEntity->GetId() == entity->GetId())
            continue;

        for(std::size_t j = 0; j<otherEntity->components.size(); j++){
            if(otherEntity->components[j].first == "solid"){
                if(otherEntity->sprite.getGlobalBounds().intersects(entity->sprite.getGlobalBounds())){
                    entity->SetVelocity(0,0);
                }
                continue;
            }
        }
    }
}
