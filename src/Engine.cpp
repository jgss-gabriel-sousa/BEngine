#include "Engine.h"
#include "States/SplashState.h"
#include <exception>

Engine::Engine(){
    UserConfigs();

    worldView = data->window.getDefaultView();
    GUIview = data->window.getDefaultView();
    actualResolution = sf::Vector2f(GUIview.getSize().x, GUIview.getSize().y);

    data->window.setVerticalSyncEnabled(true);
    data->machine.AddState(std::make_unique<SplashState>(this->data));

    sf::Image icon;
    if(icon.loadFromFile("resources/textures/icon.png")){
        data->window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
    }

    data->gui.Init(&data->assets,&data->window);

    this->Run();
}

void Engine::UserConfigs(){
    int width = actualResolution.x, height = actualResolution.y;
    bool fullscreen = false;
    std::ifstream file;
    std::string read;

    file.open(USER_CONFIG_FILE,std::ios::in);

    if(file.is_open()){
        while(!file.eof() && !file.bad()){
            std::getline(file,read);

            try{
                if(read.find("resolution") != std::string::npos){
                    read = read.substr(read.find("=")+1);
                    width = std::stoi(read.substr(0,read.find("x")));
                    height = std::stoi(read.substr(read.find("x")+1));
                }
                else if(read.find("fullscreen") != std::string::npos){
                    read = read.substr(read.find("=")+1);
                    if(read == "true")
                        fullscreen = true;
                }
            }
            catch(const std::exception&){
                std::string aux = USER_CONFIG_FILE;
                LogPush("Error in \""+aux+"\" file");
            }
        }
    }


    if(width == 0 || height == 0){
        width = START_SCREEN_WIDTH;
        height = START_SCREEN_HEIGHT;
        actualResolution = sf::Vector2f(START_SCREEN_WIDTH,START_SCREEN_HEIGHT);
    }

    if(fullscreen)
        data->window.create(sf::VideoMode(width,height),title,sf::Style::Fullscreen);
    else
        data->window.create(sf::VideoMode(width,height),title,sf::Style::Resize | sf::Style::Close | sf::Style::Titlebar);
}

void Engine::CheckFocus(){
    if(!data->window.hasFocus()){
        data->window.setFramerateLimit(10);
    }
    else{
        data->window.setFramerateLimit(framerate);
    }
}

void Engine::UpdateAndDrawEntities(){
    data->entities.Update(data->window,worldView);
}

void Engine::UpdateUI(){
    data->gui.Update();
}

void Engine::DrawUI(){
    data->gui.Draw();
}

void Engine::GlobalWindowEvents(){
    sf::Event event;
    GUIview = data->window.getDefaultView();

    while(data->window.pollEvent(event)){
        if(sf::Event::Closed == event.type){
            this->data->window.close();
        }
        if(event.type == sf::Event::Resized){
            GUIview.setSize({
                static_cast<float>(event.size.width),
                static_cast<float>(event.size.height)
            });

            actualResolution = sf::Vector2f(GUIview.getSize().x,GUIview.getSize().y);

            data->window.setView(GUIview);
        }
    }
}

void Engine::UpdateEngineInfo(float frameTime){
    data->engine.screenWidth = actualResolution.x;
    data->engine.screenHeight = actualResolution.y;

    if(frameTime != 0)
        data->engine.fps = 1/frameTime;
    else
        data->engine.fps = 0;
}

void Engine::Run(){
    float newTime = 0.0f;
    float frameTime = 0.0f;
    float interpolation = 0.0f;

    float currentTime = gameClock.getElapsedTime().asSeconds();
    float accumulator = 0.0f;

    while(data->window.isOpen()){
        CheckFocus();
        GlobalWindowEvents();

        data->machine.ProcessStateChanges();

        newTime = gameClock.getElapsedTime().asSeconds();
        frameTime = newTime - currentTime;

        if(frameTime > 0.25f)
            frameTime = 0.25f;

        UpdateEngineInfo(frameTime);

        currentTime = newTime;
        accumulator += frameTime;

        while(accumulator >= dt){
            if(!data->machine.IsEmpty()){
                data->machine.GetActiveState()->HandleInput();
                data->machine.GetActiveState()->Update(dt);
            }

            data->gui.Update();

            accumulator -= dt;
        }
        interpolation = accumulator / dt;
        data->window.clear();
        if(!data->machine.IsEmpty()){
            data->machine.GetActiveState()->Draw(interpolation);
        }

        data->window.setView(worldView);
        UpdateAndDrawEntities();
        data->window.setView(GUIview);
        DrawUI();
        data->window.display();
    }

    // Break shared_ptr<GameData> cycle held by active states on shutdown.
    data->machine.Clear();
}
