#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "UI.h"
#include "Log.h"

#define BUTTON_FONT "arial"
#define BUTTON_AUDIO "Button Click"
#define FRAMES_CLICK_ANIMATION 5

namespace UI{
    class Button : public BaseEntity{
        public:
            Button(sf::Vector2f,sf::Vector2f,std::string,std::string,sf::Font&);
            ~Button(){};

            void Update(sf::RenderWindow*,sf::View);
            void Draw(sf::RenderWindow*);
            void Set(std::string);
            int Return();
            void SetButtonColor();

        private:
            bool visible;
            bool clicked;

            std::string style;

            int framesBetweenClick = FRAMES_CLICK_ANIMATION;

            sf::RectangleShape sprite;
            sf::Text text;
    };
}
