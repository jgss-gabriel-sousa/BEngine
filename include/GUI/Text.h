#pragma once

#include <SFML/Graphics.hpp>
#include "UI.h"

namespace UI{
    class Text : public BaseEntity{
        public:
            Text(sf::Vector2f position, std::string text, sf::Font& font, bool visible);
            ~Text() override = default;

            void Update(sf::RenderWindow*,sf::View) override;
            void Draw(sf::RenderWindow*) override;
            void Set(std::string) override;
            int Return() override;

            void Click(){}

        private:
            bool visible = true;

            sf::Text text;
    };
}
