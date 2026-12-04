#include "Components.h"
#include "InputManager.h"
#include <SFML/Graphics.hpp>

void Draggable(Entity* entity, std::string argument,sf::RenderWindow& window, sf::View worldView){
    static bool clicked = false;
    static std::string id;

    if(sf::Mouse::isButtonPressed(sf::Mouse::Left) && clicked == false){
        if(entity->sprite.getGlobalBounds().contains(sf::Vector2f(window.mapPixelToCoords(sf::Mouse::getPosition(window),worldView)))){
            clicked = true;
            id = entity->GetId();
        }
    }

    if(clicked == true && entity->GetId() == id){
        entity->sprite.setPosition(sf::Vector2f(window.mapPixelToCoords(sf::Mouse::getPosition(window),worldView)));

        if(!sf::Mouse::isButtonPressed(sf::Mouse::Left)){
            clicked = false;
        }
    }
}
