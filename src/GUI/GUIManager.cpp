#include "GUI/GUIManager.h"

void GUIManager::Init(AssetManager* asset, sf::RenderWindow* window){
    this->asset = asset;
    this->window = window;
}

void GUIManager::Update(){
    if(window == nullptr){
        return;
    }

    for(auto& element : elements){
        if(element.second){
            element.second->Update(window,window->getDefaultView());
        }
    }
}

void GUIManager::Draw(){
    if(window == nullptr){
        return;
    }

    sf::View worldView = window->getView();
    window->setView(window->getDefaultView());

    for(auto& element : elements){
        if(element.second){
            element.second->Draw(window);
        }
    }

    window->setView(worldView);
}

int GUIManager::getReturn(std::string name){
    auto it = elements.find(name);
    if(it != elements.end() && it->second){
        return it->second->Return();
    }
    return 0;
}

void GUIManager::Set(std::string name,std::string argument){
    auto it = elements.find(name);
    if(it != elements.end() && it->second){
        it->second->Set(argument);
    }else{
        LogPush("Warning: GUIManager::Set called for unknown element \""+name+"\"");
    }
}

void GUIManager::Remove(std::string name){
    elements.erase(name);
}

void GUIManager::Reset(){
    elements.clear();
}

void GUIManager::AddButton(std::string name,sf::Vector2f position,sf::Vector2f Size,std::string text,std::string style){
    if(asset == nullptr){
        return;
    }
    elements[name] = std::make_unique<UI::Button>(position,Size,text,style,asset->GetFont(BUTTON_FONT));
}

void GUIManager::AddText(std::string name,sf::Vector2f position, std::string text, std::string font, bool visible){
    if(asset == nullptr){
        return;
    }
    elements[name] = std::make_unique<UI::Text>(position,text,asset->GetFont(font),visible);
}

void GUIManager::AddBar(std::string name,sf::Color color,float* posX,float* posY,int* value,int* maxValue,int width,int thickness,bool visible){
    //elements[name] = new UI::Bar(float* posX,float* posY,int* value,int* maxValue,sf::Color color,int width,int thickness,bool visible);
}

void GUIManager::AddHotbar(std::string name,sf::Vector2f position,int elements,bool visible){
    //elements[name] = new UI::Hotbar(position,elements,visible);
}
