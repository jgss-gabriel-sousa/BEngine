#pragma once

#include <SFML/Graphics.hpp>
#include "UI.h"

namespace UI{
    class Bar : public BaseEntity{
        public:
            Bar(float* posX,float* posY,int* value,int* maxValue,sf::Color color,int width,int thickness,bool visible);
            ~Bar(){};

            void Update();
            void Draw();
            int Return();

        private:
            bool visible = true;

            sf::RectangleShape bar;
            sf::RectangleShape barBackground;

            float barWidth = 0.0f;
            float barThickness = 0.0f;

            sf::Vector2f position{0.0f, 0.0f};
            float* posX = nullptr;
            float* posY = nullptr;

            int* value = nullptr;
            int* maxValue = nullptr;
    };
}
