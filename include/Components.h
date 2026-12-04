#pragma once

#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include "Entity.h"

//Physics
extern void Gravity(Entity*, std::string);
extern void Bullet(Entity*, std::string);
extern void Wrap(Entity*, std::string, sf::RenderWindow&, sf::View);
extern void Solid(Entity*, std::string, const std::vector<Entity*>&);

//Gameplay
extern void Movement(Entity*, std::string);
extern void Rotate(Entity*, std::string);
extern void SnapToGrid(Entity*, std::string);

//UI
extern void Draggable(Entity*, std::string, sf::RenderWindow&, sf::View);
extern void Debug(Entity*, std::string);
