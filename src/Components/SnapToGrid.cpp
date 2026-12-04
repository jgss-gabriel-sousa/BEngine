#include "Components.h"

void SnapToGrid(Entity* entity, std::string argument){
    int distance = std::stoi(argument);
    int auxX = entity->GetX()/distance;
    int auxY = entity->GetY()/distance;

    entity->SetPosition(auxX*distance,auxY*distance);
}
