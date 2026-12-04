#include "Components.h"

void Debug(Entity* entity, std::string argument){
    if(argument == "position"){
        LogPush(entity->GetId()+": "+std::to_string((int)entity->GetX())+","+std::to_string((int)entity->GetY()));
    }
    else if(argument == "size"){
        LogPush(entity->GetId()+": "+std::to_string((int)entity->GetWidth())+","+std::to_string((int)entity->GetHeight()));
    }
}
