
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Kotoba.hpp"
#include "Kotoba/Prefab/UI/Button.hpp"
#include "Kotoba/Systems/Input/EventDispatcher.hpp"
#include "Kotoba/Systems/Input/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Time/Types.hpp"
#include "Kotoba/Systems/Window/Window.hpp"
#include <iostream>
#include <string>
#include <vector>

namespace Test{

    using namespace Kotoba;

    WindowConfig windowConfig{
            .icon = {},
            .title = "Game",
            .dimensions = {1920, 1080},
            .position = {0,0},
            .targetFPS = 60,
            .flags = WindowFlag::Resizable,
    };

    RenderConfig renderConfig{
        .baseResolution = {1920, 1080},
    };

    SceneConfig sceneConfig{

        .initialScene = "main",
        .autoSwapOnCreation = false,
        .destroyPreviousOnSwap = false
    };

    struct TestConfig{

        WindowConfig window{windowConfig};
        RenderConfig renderer{renderConfig};
        SceneConfig scene{sceneConfig};
        std::filesystem::path projectRoot{"/home/xd"};
        Seconds updateInterval{1};
        u32 maxUpdatesPerFrame{5};
    };              

    struct Resources{

        ResourceID texture;
        ResourceID music;
        ResourceID font;
    };

    struct TestObjects{
        
        Sprite sprite;
        Label label;
        MusicEmitter music;
        Textbox textbox;
        Button button;
        DialogueBox dialogue;

        Scene::Entity spriteEntity;
        Scene::Entity labelEntity;
        Scene::Entity musicEntity;
        Scene::Entity textboxEntity;
        Scene::Entity buttonEntity;
        Scene::Entity dialogueEntity;
    };

    Engine createEngine(const TestConfig& testConfig){

        EngineConfig config{
            
            .projectRoot = testConfig.projectRoot,
            .window = testConfig.window,
            .renderer = testConfig.renderer,
            .scene = testConfig.scene,
        };

        return Engine{config};
    }

    void createGlobals(Engine& engine){
    
        //engine.persistency().globalVariables().set("affection", 0);
        //engine.persistency().globalVariables().set(std::string{"message"}, std::string{"hello everynyan"});    
    }

    Scene* initializeScenes(Engine& engine, const TestConfig& config){

        engine.scene().create("second");
        engine.scene().swap(engine.persistency().loadSave(config.projectRoot, 0));
        //engine.scene().swap("main");
        return engine.scene().activeScene();
    }

    Resources loadResources(Engine& engine){

        auto& resources = engine.resources().resources();

        return{

            .texture = resources.loadTexture("Pictures/wallhaven-dp81rj.png"),
            .music = resources.loadMusic("Downloads/bgm.ogg"),
            .font = resources.loadFont("Downloads/font.ttf")
        };
    }

    TestObjects createPrefabs(Engine& engine, const Resources& resources){

        auto windowSize = engine.window().getSize();

        Sprite sprite{
            resources.texture,
            {0, 0},
            {static_cast<i32>(windowSize.x), static_cast<i32>(windowSize.y)
            },Kotoba::Color{255, 255, 255, 255}};

        sprite.zOrder = -10;

        Label label{resources.font, "hello", {500.f, 10.f}, 24.f, {255, 0, 0, 255}};

        MusicEmitter music{resources.music, true, true};

        Textbox textbox{resources.font, {0, 50}, {500, 500}, "hello world", 23};

        Button button{resources.texture, {200, 200}, {300, 300}, {255, 255, 255, 255}};

        button.font = resources.font;
        button.label = "this is a button";
        button.hasText = true;

        button.input.watchedSignals.push_back(InputDevice::Mouse::Button::Right);

        textbox.textColor.data = Kotoba::Color{100, 255, 255, 255};
        textbox.boxColor.data = Kotoba::Color{255, 0, 255, 255};

        DialogueBox dialogue{resources.font,{
                "Welcome to Kotoba!",
                "click to advance lines."
            },
            Vec2f{0, 900},
            Vec2i{static_cast<i32>(engine.window().getSize().x), 150}
        };

        return{

            .sprite = std::move(sprite),
            .label = std::move(label),
            .music = std::move(music),
            .textbox = std::move(textbox),
            .button = std::move(button),
            .dialogue = std::move(dialogue)
        };
    }

    void configureDialogue(TestObjects& objects,Scene& scene){

        auto& dialogue = objects.dialogue;

        dialogue.input.addBinding(InputConditions::SignalDown( InputDevice::Mouse::Button::Left),[&dialogue, &scene](const InputDevice::Event&) {

                if(!dialogue.dialogue.next()) return;

                auto* text = scene.get<TextComponent>(dialogue.textEntity());

                if(!text) return;

                if(!dialogue.dialogue.current()) return;

                text->text = *dialogue.dialogue.current();

            });

        dialogue.input.addBinding(InputConditions::SignalPressed( InputDevice::Mouse::Button::Right), [&dialogue, &scene](const InputDevice::Event&) {

             if(!dialogue.dialogue.previous()) return;

                auto* text = scene.get<TextComponent>(dialogue.textEntity());

                if(!text) return;

                if(!dialogue.dialogue.current()) return;
                
                text->text = *dialogue.dialogue.current();

        });

        dialogue.pointerTarget.priority = 100;
    }

    void spawnEntities(TestObjects& objects, Scene& scene){

        objects.dialogueEntity = objects.dialogue.spawn(scene);

        objects.spriteEntity = objects.sprite.spawn(scene);
        objects.labelEntity = objects.label.spawn(scene);
        objects.musicEntity = objects.music.spawn(scene);
        objects.textboxEntity = objects.textbox.spawn(scene);
        objects.buttonEntity = objects.button.spawn(scene);
    }

    void configureGlobalInput(Engine& engine, TestObjects& objects){

        auto& dispatcher = engine.input().dispatcher();

        dispatcher.bind(InputConditions::SignalPressed(InputDevice::Keyboard::Button::Space),[&engine](const InputDevice::Event&){
            
            engine.persistency().createSave("", 0, engine.scene().currentSceneID());

            engine.scene().swap("second");

            std::cout << "affection: " << *engine.persistency().globalVariables().getCopy<i32>("affection") << "\n";

        });

        dispatcher.bind(InputConditions::SignalDown(InputDevice::Mouse::Button::Left),[&objects](const InputDevice::Event& event){

                std::cout << "MOUSE POS: (" << event.mousePosition.x << ", " << event.mousePosition.y << ")\n";

                auto* text = objects.label.getComponent<TextComponent>();

                static u32 count{4294967260};

                count += 10;

                text->text = std::to_string(count);
            }
        );

        dispatcher.bind(InputConditions::SignalPressed(InputDevice::Mouse::Button::Right), [](const InputDevice::Event&) {

                
            }
        );
    }

    void configureEntityInput(TestObjects& objects, Scene& scene){

        auto* input = scene.get<InputComponent>(objects.buttonEntity);

        if(!input) return;

        input->addBinding(InputConditions::SignalDown(InputDevice::Mouse::Button::Left), [&scene, &objects](const InputDevice::Event& event) {

            auto* transform = scene.get<TransformComponent>(objects.buttonEntity);

            if(!transform) return;

            transform->position.x += event.mouseDelta.x;
            transform->position.y += event.mouseDelta.y;
        });

        input->addBinding(InputConditions::SignalPressed( InputDevice::Mouse::Button::Right), [&scene, &objects](const InputDevice::Event&) {

            auto* transform = scene.get<TransformComponent>(objects.buttonEntity);

            if(!transform) return;

            transform->position.x = 100;
            transform->position.y = 10;
        });
    }

    void runEngine(Engine& engine, TestObjects& objects, const TestConfig& config){

        engine.run([&engine, &objects, &config](Seconds) {

            std::cout << "Button x: " << objects.button.transform.position.x << " Button y: " << objects.button.transform.position.y << "\n";

            auto& event = engine.input().inputEvents().input().getEvent();

            std::cout << "Mouse position: (" << event.mousePosition.x << ", " << event.mousePosition.y << ")\n";

            },config.updateInterval, config.maxUpdatesPerFrame);
    }

}

int main(){

    try{

        Test::TestConfig config{};

        auto engine = Test::createEngine(config);

        Test::createGlobals(engine);

        auto* scene = Test::initializeScenes(engine, config);

        if(!scene) throw std::runtime_error("No active scene");
        
        auto resources = Test::loadResources(engine);

        auto objects = Test::createPrefabs(engine,resources);

        Test::configureDialogue(objects, *scene);

        Test::spawnEntities(objects, *scene);

        Test::configureGlobalInput(engine, objects);

        Test::configureEntityInput(objects, *scene);

        Test::runEngine(engine, objects, config);

    }
    catch(const Kotoba::Exception& e){

        std::cout << e.what() << '\n';

        std::cout << "CODE: " << static_cast<Kotoba::u32>(e.getCode()) << '\n';
        
    }catch(const std::exception& e){

        std::cout << e.what() << '\n';
    }

    return 0;
}
