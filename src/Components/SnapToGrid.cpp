#include "Components.h"
#include <exception>

void SnapToGrid(Entity* entity, std::string argument){
    int distance = 0;
    try{
        distance = std::stoi(argument);
    }
    catch(const std::exception&){
        LogPush("exception in \"SnapToGrid Component\" argument");
        return;
    }

    if(distance <= 0){
        return;
    }

    int auxX = static_cast<int>(entity->GetX()) / distance;
    int auxY = static_cast<int>(entity->GetY()) / distance;

    entity->SetPosition(static_cast<float>(auxX * distance), static_cast<float>(auxY * distance));
}
