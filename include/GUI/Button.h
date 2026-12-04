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
            ~Button() override = default;

            void Update(sf::RenderWindow*,sf::View) override;
            void Draw(sf::RenderWindow*) override;
            void Set(std::string) override;
            int Return() override;
            void SetButtonColor();

        private:
            bool visible = true;
            bool clicked = false;

            std::string style;

            int framesBetweenClick = -1;

            sf::RectangleShape sprite;
            sf::Text text;
    };
}
