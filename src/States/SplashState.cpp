#include "States/SplashState.h"

SplashState::SplashState(GameDataRef data) : data(data){
}

SplashState::~SplashState(){
    if(data){
        data->entities.RemoveEntity(entity);
        data->entities.RemoveEntity(entity2);
        data->gui.Remove("test");
    }
}

void SplashState::Init(){
    entity = &data->entities.CreateEntity("box", sf::Vector2f(START_SCREEN_WIDTH / 4.0f, START_SCREEN_HEIGHT / 4.0f));
    entity2 = &data->entities.CreateEntity("box2", sf::Vector2f(START_SCREEN_WIDTH / 2.0f, START_SCREEN_HEIGHT / 2.0f));

    entity->SetColor(sf::Color(0,255,0,255));
    entity2->SetColor(sf::Color(255,0,0,255));

    entity->SetSize(40,50);
    entity2->SetSize(500,50);

    entity->AddComponent("draggable","");
    entity->AddComponent("solid","");
    entity2->AddComponent("solid","");
    entity->AddComponent("bullet","1.0");
    entity->AddComponent("wrap","");
    entity2->AddComponent("wrap","");

    data->gui.AddButton("test",sf::Vector2f(data->engine.screenWidth-50,data->engine.screenHeight-50),sf::Vector2f(100,100),"text","light");
}

void SplashState::HandleInput(){
    ;
}

void SplashState::Update(float dt){
    data->gui.Set("test","text="+std::to_string(data->engine.fps));
}

void SplashState::Draw(float dt){
    ;
}







