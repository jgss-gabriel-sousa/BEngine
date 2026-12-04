#include "Components.h"
#define PI 3.141592

void Bullet(Entity* entity, std::string argument){
    float speed = static_cast<float>(std::stod(argument));

    entity->SetVelocity(0,0);
    entity->SetVelocity(std::sin((PI/180)*entity->sprite.getRotation()) * speed,
                        std::cos((PI/180)*entity->sprite.getRotation()) * speed);
}
