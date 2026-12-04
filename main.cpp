#include "Kotoba/Kotoba.hpp"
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

        auto entity = scene->create();
        auto entity2 = scene->create();
        auto entity3 = scene->create();
        auto entity4 = scene->create();
        auto entity5 = scene->create();
        //something something
        Kotoba::Circle circle{100.0f};
        Kotoba::Color color{0,0,0,255};
        Kotoba::TransformComponent transform{{100, 100}, {1, 1}, 0.f};
        Kotoba::GeometryComponent rect{Kotoba::Rectangle{{1000,1000}}};
        Kotoba::AudioPlaybackComponent playback{Kotoba::PlaybackState::Playing, false, true};
        Kotoba::MusicComponent musicComp{musicID};
        Kotoba::AudioVolumeComponent volume{100};

        Kotoba::Point point{{0,0}};
        Kotoba::Color color2{255, 0, 255, 255};

        Kotoba::Color color3{255, 0, 0, 255};

        Kotoba::TextComponent text{"hello", 24, 1, fontID};
        Kotoba::Color color4{0,0,0, 255};

        Kotoba::InputComponent input{.watchedSignals = {

            Kotoba::InputDevice::Keyboard::Button::Space,
            Kotoba::InputDevice::Mouse::Button::Left,
            Kotoba::InputDevice::Mouse::Button::Right
        }};

        scene->add<Kotoba::GeometryComponent>(entity, circle);
        scene->add<Kotoba::ColorComponent>(entity, color);

        scene->add<Kotoba::GeometryComponent>(entity2, point);
        scene->add<Kotoba::ColorComponent>(entity2, color2);

        scene->add<Kotoba::TextureComponent>(entity3, textureID);
        scene->add<Kotoba::ColorComponent>(entity3, color3);
        scene->add<Kotoba::TransformComponent>(entity3, transform);
        scene->add<Kotoba::GeometryComponent>(entity3, rect);

        scene->add<Kotoba::MusicComponent>(entity4, musicComp);
        scene->add<Kotoba::AudioPlaybackComponent>(entity4, playback);
        scene->add<Kotoba::AudioVolumeComponent>(entity4, volume);
        
        scene->add<Kotoba::TextComponent>(entity5, text);
        scene->add<Kotoba::ColorComponent>(entity5, color4);
        scene->add<Kotoba::TransformComponent>(entity5, transform);
        scene->add<Kotoba::InputComponent>(entity5, input);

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

            //std::cout << "application has been running for: " << engine.time().clock().unscaledElapsedTime() << " seconds\n";

        }, Kotoba::Seconds{1}, 10);

    }catch(const Kotoba::Exception& e){

        std::cout << e.what();
        std::cout << "CODE:" <<  static_cast<Kotoba::u32>(e.getCode());
    }

    return 0;
}