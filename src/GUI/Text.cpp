#include "GUI/Text.h"

UI::Text::Text(sf::Vector2f position, std::string text, sf::Font& font, bool visible){
    this->text.setString(text);
    this->text.setFont(font);
    this->text.setPosition(position);
    this->visible = visible;
}

void UI::Text::Update(sf::RenderWindow* window, sf::View view){
    ;
}

void UI::Text::Set(std::string argument){
    if(argument == "invisible"){
        visible = false;
    }
    else if(argument == "visible"){
        visible = true;
    }
    else if(argument.find("text=") != std::string::npos){
        text.setString(argument.substr(argument.find("=")+1));
    }
}

int UI::Text::Return(){
    return -1;
}

void UI::Text::Draw(sf::RenderWindow* window){
    if(visible && window != nullptr){
        window->draw(text);
    }
}
