#include "Kotoba/Components/AudioComponents.hpp"
#include "Kotoba/Core/Resources.hpp"
#include "Kotoba/Kotoba.hpp"
#include "Kotoba/Prefab/Label.hpp"
#include "Kotoba/Systems/Audio/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include <iostream>

int main(){

        try{

        Kotoba::EngineConfig config{.projectRoot{"/home/xd"},.windowConfig{}};

        Kotoba::Engine engine{config};
        
        //engine.persistency().globalVariables().set("opening_message", std::string{"hello everynyan"});

        auto& resourceSystem = engine.resources();
        
        engine.scene().create("main");

        //engine.scene().swap("main");

        engine.scene().swap(engine.persistency().loadSave("/home/xd", 0));
        auto* scene = engine.scene().activeScene();

        
        auto textureID = resourceSystem.resources().loadTexture("Pictures/wallhaven-dp81rj.png");
        auto musicID = resourceSystem.resources().loadMusic("Downloads/bgm.ogg");
        auto fontID = resourceSystem.resources().loadFont("Downloads/font.ttf");

        Kotoba::Sprite spritePrefab{

            textureID,
            {100.0f, 100.0f},
            {500, 500},
            Kotoba::Color{255, 0, 0, 255}
        };

        Kotoba::Label labelPrefab{

            fontID,
            "hello",
            {500.f, 10.f},
            24.f,
            {255, 0, 0, 255}
        };

        Kotoba::Scene::Entity spriteEntity = spritePrefab.spawn(*scene);
        Kotoba::Scene::Entity labelEntity = labelPrefab.spawn(*scene);
        
        Kotoba::AudioPlaybackComponent playback{.state = Kotoba::PlaybackState::Playing, .looping = false, .shouldPlay = true};

        scene->add<Kotoba::MusicComponent>(labelEntity, musicID);
        scene->add<Kotoba::AudioPlaybackComponent>(labelEntity, playback);

        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Keyboard::Button::Space),
        [&engine](){

            std::cout << "SWAPING\n";
            engine.persistency().createSave("/home/xd", 0, engine.scene().currentSceneID(), "hello");
            engine.scene().swap("second");
        });

        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Mouse::Button::Left
        ),
        [&engine](){

            const auto* message = engine.persistency().globalVariables().getPtr<std::string>("opening_message");

            if(!message) return;

            std::cout << *message;

        });

        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Mouse::Button::Right
        ),
        [&engine](){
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