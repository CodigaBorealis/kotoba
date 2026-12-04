#include "Kotoba/Kotoba.hpp"
#include "Kotoba/Prefab/UI/Button.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Window/Window.hpp"
#include <iostream>

int main(){

        try{

        Kotoba::EngineConfig config{.projectRoot{"/home/xd"},.windowConfig{}};

        
        Kotoba::Engine engine{config};
        
        //engine.persistency().globalVariables().set("opening_message", std::string{"hello everynyan"});

        auto& resourceSystem = engine.resources();
        
        engine.scene().create("main");
        engine.scene().create("second");

        //engine.scene().swap("main");

        engine.scene().swap(engine.persistency().loadSave("/home/xd", 0));
        auto* scene = engine.scene().activeScene();

        
        auto textureID = resourceSystem.resources().loadTexture("Pictures/wallhaven-dp81rj.png");
        auto musicID = resourceSystem.resources().loadMusic("Downloads/bgm.ogg");
        auto fontID = resourceSystem.resources().loadFont("Downloads/font.ttf");

        auto windowSize = engine.window().getSize();

        Kotoba::Sprite spritePrefab{

            textureID,
            {0, 0},
            {10, 10},
            Kotoba::Color{255, 255, 255, 255}
        };

        Kotoba::Label labelPrefab{

            fontID,
            "hello",
            {500.f, 10.f},
            24.f,
            {255, 0, 0, 255}
        };

        Kotoba::MusicEmitter musicPrefab{

            musicID,
            true,
            true
        };

        Kotoba::Textbox textboxPrefab{

            fontID,
            {0,50},
            {500,500},
            "hello world",
            23
        };

        Kotoba::Button buttonPrefab{

            textureID,
            {100, 100},
            {200, 200},
            {255, 255, 255, 255}
        };

        buttonPrefab.font = fontID;
        buttonPrefab.label = "this is a button";
        buttonPrefab.hasText = true;

        textboxPrefab.textColor.data = Kotoba::Color{100,255,255,255};
        textboxPrefab.boxColor.data = Kotoba::Color{255,0,255,255};

        Kotoba::Scene::Entity spriteEntity = spritePrefab.spawn(*scene);
        Kotoba::Scene::Entity labelEntity = labelPrefab.spawn(*scene);
        Kotoba::Scene::Entity musicEntity = musicPrefab.spawn(*scene);
        Kotoba::Scene::Entity textboxEntity = textboxPrefab.spawn(*scene);
        Kotoba::Scene::Entity buttonEntity = buttonPrefab.spawn(*scene);
        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Keyboard::Button::Space),
        [&engine](const Kotoba::InputDevice::Event& event){

            std::cout << "SWAPING\n";
            engine.persistency().createSave("/home/xd", 0, engine.scene().currentSceneID(), "hello");
            engine.scene().swap("second");
        });

        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Mouse::Button::Left
        ),
        [&engine](const Kotoba::InputDevice::Event& event){

            std::cout << "MOUSE POS: (" << event.mousePosition.x << ", " << event.mousePosition.y << ")\n";

        });

        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Mouse::Button::Right
        ),
        [&engine](const Kotoba::InputDevice::Event& event){
            std::cout << "Right mouse clicked!\n";
        });
        
        engine.run([&engine](Kotoba::Seconds){


        }, Kotoba::Seconds{1}, 10);

    }catch(const Kotoba::Exception& e){

        std::cout << e.what();
        std::cout << "CODE:" <<  static_cast<Kotoba::u32>(e.getCode());
    }

    return 0;
}