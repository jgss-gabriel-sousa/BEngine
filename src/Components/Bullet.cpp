#include "Components.h"
#include <exception>

void Bullet(Entity* entity, std::string argument){
    constexpr float kPi = 3.14159265f;
    float speed = 0.0f;
    try{
        speed = static_cast<float>(std::stod(argument));
    }
    catch(const std::exception&){
        LogPush("exception in \"Bullet Component\" argument");
        return;
    }

    entity->SetVelocity(0.0f, 0.0f);
    entity->SetVelocity(std::sin((kPi / 180.0f) * entity->sprite.getRotation()) * speed,
                        std::cos((kPi / 180.0f) * entity->sprite.getRotation()) * speed);
}
