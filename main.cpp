#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Kotoba.hpp"
#include "Kotoba/Prefab/UI/Button.hpp"
#include "Kotoba/Systems/Input/EventDispatcher.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Window/Window.hpp"
#include <iostream>
#include <raylib.h>
#include <variant>

int main(){

        try{

        Kotoba::EngineConfig config{.projectRoot{"/home/xd"},.windowConfig{.flags = Kotoba::Window::Flag::Resizable}};

        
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
            {1000, 1000},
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
            {200, 200},
            {300, 300},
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

        buttonPrefab.input.bindings.push_back({Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Keyboard::Button::Space),
        [&engine](const Kotoba::InputDevice::Event& event){

            std::cout << "SWAPING\n";
            engine.persistency().createSave("/home/xd", 0, engine.scene().currentSceneID(), "hello");
            engine.scene().swap("second");
        }});
        
        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Keyboard::Button::Space),
        [&engine](const Kotoba::InputDevice::Event& event){

            std::cout << "MOUSE POS: (" << event.mousePosition.x << ", " << event.mousePosition.y << ")\n";
        });

        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalDown(Kotoba::InputDevice::Mouse::Button::Left
        ),
        [&engine,  &labelPrefab](const Kotoba::InputDevice::Event& event){

            std::cout << "MOUSE POS: (" << event.mousePosition.x << ", " << event.mousePosition.y << ")\n";
            
            auto* text = labelPrefab.getComponent<Kotoba::TextComponent>();

            static Kotoba::u32 count{4294967260};

            count += 10;
            text->text = std::to_string(count);

        });

        engine.input().dispatcher().bind(
        Kotoba::InputConditions::SignalPressed(Kotoba::InputDevice::Mouse::Button::Right
        ),
        [&engine](const Kotoba::InputDevice::Event& event){

 
        });

        engine.run([&engine, &buttonPrefab](Kotoba::Seconds){

            std::cout << "MOUSE POS: (" << engine.input().input().getEvent().mousePosition.x << ", " << engine.input().input().getEvent().mousePosition.y << ")\n";
            
            auto* rect = std::get_if<Kotoba::Rectangle>(&buttonPrefab.geometry.data);

            if(!rect) return;

            std::cout << "BUTTON RECTANGLE: (height: " << rect->dimensions.x << " , width:" << rect->dimensions.y << " , x: " << buttonPrefab.transform.position.x << " , y:" << buttonPrefab.transform.position.y << "\n";

        }, Kotoba::Seconds{0.2}, 100);

    }catch(const Kotoba::Exception& e){

        std::cout << e.what();
        std::cout << "CODE:" <<  static_cast<Kotoba::u32>(e.getCode());
    }

    return 0;
}