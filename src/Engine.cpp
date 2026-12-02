#include "Kotoba/Engine.hpp"
#include "Kotoba/Resources/ResourceSubsystem.hpp"
#include "Kotoba/Time/Time.hpp"
#include "Kotoba/Components/Components.hpp"
#include "Kotoba/Audio/AudioPlayer.hpp"
#include "Kotoba/Input/Input.hpp"
#include "Kotoba/Renderer/Renderer.hpp"
#include "Kotoba/Scene/Scene.hpp"
#include "Kotoba/SharedData/SharedData.hpp"

#include <vector>
namespace Kotoba{
//Should order this better eventually
    struct Engine::Impl{

        explicit Impl(const EngineConfig& config)
            :
            window(config.windowConfig),
            renderer(window),
            resourceSystem(config.projectRoot),
            extractor(resourceSystem.resources())
            {}

        Window window;
        Renderer renderer;
        AudioPlayer audio;
        ResourceSubsystem resourceSystem;
        Scene activeScene;
        SceneExtractor extractor;
        Input input;
        EventDispatcher events;
        SharedData sharedData;
        Clock clock;

        void render(){

            //this code should be moved to a subsystem or smth
            renderer.beginFrame();
            
            auto commands = extractor.collectDrawCommands(activeScene);
            renderer.submitBatch(commands);

            renderer.draw();
            renderer.endFrame();
        }

        void update(){

            //this shouldnt be here
            auto audioCommands= extractor.collectAudioCommands(activeScene); 

            audio.submitBatch(audioCommands);
            audio.execute();

            activeScene.forEachEntity([this](Scene::Entity entity){

                if(auto* playback = activeScene.get<AudioPlaybackComponent>(entity)){

                    if(playback->shouldPlay) playback->shouldPlay = false;
                }
            });
        }

        void pollInputAndDispatch(){

            input.update();

            std::vector<InputDevice::Event> frameEvents{};
            
            const auto& currentState = input.getEvent();

            activeScene.forEachEntity([&](Scene::Entity entity) {
                
                auto* comp = activeScene.get<InputComponent>(entity);

                if(!comp) return;

                if(!comp->eventQueue.empty()){

                    frameEvents.insert(frameEvents.end(), std::make_move_iterator(comp->eventQueue.begin()), std::make_move_iterator(comp->eventQueue.end()));

                    comp->eventQueue.clear();
                }
                
                for(const auto& signal : comp->watchedSignals){

                    InputDevice::ButtonState buttonState{};

                    if(input.isPressed(signal)){

                        buttonState.state = InputDevice::InputState::Pressed;

                    }else if(input.isReleased(signal)){

                        buttonState.state = InputDevice::InputState::Released;

                    }else if(input.isDown(signal)){

                        buttonState.state = InputDevice::InputState::Down;

                    }else{

                        buttonState.state = InputDevice::InputState::Up;
                    }

                    if(currentState.signal == signal){

                        buttonState.heldDuration = currentState.buttonState.heldDuration;
                        buttonState.clicked = currentState.buttonState.clicked;
                    }

                    InputDevice::Event event{};
                    event.signal = signal;
                    event.buttonState = buttonState;
                    event.mousePosition = currentState.mousePosition;
                    event.mouseDelta = currentState.mouseDelta;

                    frameEvents.push_back(std::move(event));
                }
            });

            events.submitBatch(std::move(frameEvents));
            events.dispatch();
        }
    };

    Engine::Engine(const EngineConfig& config)
        :
        impl(std::make_unique<Impl>(config))
        {}

    Engine::~Engine() = default;

    void Engine::run(const std::function<void(Seconds dt)>& updateCallback, Seconds updateInterval){

        Seconds accumulator{0};

        while(!impl->window.shouldClose()){

            impl->clock.tick();

            impl->update();

            accumulator += impl->clock.deltaTime();

            if(updateCallback && accumulator >= updateInterval){
                
                updateCallback(impl->clock.deltaTime());

                accumulator -= updateInterval;
            }

            impl->render();

            impl->pollInputAndDispatch();
        }
    }

    Window& Engine::window(){

        return impl->window;
    }

    ResourceSubsystem& Engine::resources(){

        return impl->resourceSystem;
    }

    Scene& Engine::scene(){

        return impl->activeScene;
    }

    AudioPlayer& Engine::audio(){

        return impl->audio;
    }

    Clock& Engine::clock(){

        return impl->clock;
    }

    EventDispatcher& Engine::dispatcher(){

        return impl->events;
    }

    SharedData& Engine::globalContext(){

        return impl->sharedData;
    }
}   