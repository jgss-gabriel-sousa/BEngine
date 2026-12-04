#pragma once

#include "GUI/Button.h"
#include "GUI/Text.h"
#include "GUI/Hotbar.h"
#include "GUI/Bar.h"

#include "AssetManager.h"

#include <map>
#include <memory>
#include <string>

class GUIManager{
public:
    enum Style{
        light,
        dark
    };

    GUIManager() = default;
    ~GUIManager() = default;

    void Init(AssetManager* asset, sf::RenderWindow* window);
    void Update();
    void Draw();
    void Set(std::string name,std::string argument);
    void Reset();
    void Remove(std::string name);

    void AddButton(std::string,sf::Vector2f,sf::Vector2f,std::string,std::string);
    void AddText(std::string name,sf::Vector2f position,std::string text,std::string font,bool visible);
    void AddBar(std::string name,sf::Color color,float* posX,float* posY,int* value,int* maxValue,int width,int thickness,bool visible);
    void AddHotbar(std::string name,sf::Vector2f position,int elements,bool visible);

    int getReturn(std::string name);

private:
    std::map<std::string,std::unique_ptr<UI::BaseEntity>> elements;

    AssetManager* asset = nullptr;
    sf::RenderWindow* window = nullptr;
};
