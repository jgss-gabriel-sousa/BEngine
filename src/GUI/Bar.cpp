#include "GUI/Bar.h"

UI::Bar::Bar(float* posX,float* posY,int* value,int* maxValue,sf::Color color,int width,int thickness,bool visible){
    this->visible = visible;
    this->posX = posX;
    this->posY = posY;
    this->value = value;
    this->maxValue = maxValue;
    barWidth = width;
    barThickness = thickness;

    bar.setFillColor(color);
    bar.setSize(sf::Vector2f(barWidth,barThickness));

    barBackground.setFillColor(sf::Color::Black);
    barBackground.setSize(sf::Vector2f(barWidth,barThickness));
    barBackground.setOrigin(0,0);
}

void UI::Bar::Update(){
    if(posX == nullptr || posY == nullptr || value == nullptr || maxValue == nullptr || *maxValue <= 0){
        return;
    }

    position = sf::Vector2f(*posX,*posY);

    bar.setPosition(position.x,position.y-40);
    float ratio = static_cast<float>(*value) / static_cast<float>(*maxValue);
    if(ratio < 0.0f){
        ratio = 0.0f;
    }
    bar.setSize(sf::Vector2f(barWidth * ratio,barThickness));
    barBackground.setPosition(position.x,position.y-40);
}

int UI::Bar::Return(){
    return (value != nullptr) ? *value : 0;
}

void UI::Bar::Draw(){
    if(visible){
        //_data->window.draw(barBackground);
        //_data->window.draw(bar);
    }
}
