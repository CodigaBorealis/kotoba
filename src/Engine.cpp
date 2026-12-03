#include "Kotoba/Core/Engine.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Input/InputSubsystem.hpp"
#include "Kotoba/Systems/Resources/ResourceSubsystem.hpp"
#include "Kotoba/Systems/Audio/AudioSubsystem.hpp"
#include "Kotoba/Systems/Presentation/PresentationSubsystem.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Persistency/SharedData/SharedData.hpp"
#include "Kotoba/Systems/Time/TimeSubsystem.hpp"

namespace Kotoba{

    struct Engine::Impl{

        explicit Impl(const EngineConfig& config)
            :
            window(config.windowConfig),
            resources(config.projectRoot),
            graphics(window, resources.resources()),
            audio(resources.resources())
            {}

        Window window;
        ResourceSubsystem resources;
        PresentationSubsystem graphics;
        AudioSubsystem audio;
        Scene activeScene;
        InputSubsystem input;
        SharedData sharedData;
        TimeSubsystem time;
    };

    Engine::Engine(const EngineConfig& config)
        :
        impl(std::make_unique<Impl>(config))
        {}

    Engine::~Engine() = default;

    void Engine::run(const std::function<void(Seconds dt)>& updateCallback, Seconds updateInterval, u32 maxUpdatesPerFrame){
        
        if(updateCallback && updateInterval <= Seconds{0}) throw Kotoba::TimeException("Update interval must be positive", ErrorCode::InvalidArgument);

        u32 updates{0};

        if(updateCallback) impl->time.setUpdateInterval(updateInterval);

        while(!impl->window.shouldClose()){

            impl->time.update();

            impl->input.update(impl->activeScene);

            updates = 0;

            while(updateCallback && impl->time.shouldUpdate() && updates < maxUpdatesPerFrame){

                updateCallback(impl->time.fixedDeltaTime());

                impl->time.consumeUpdate();
                
                updates++;
            }

            impl->audio.manageAudio(impl->activeScene);

            impl->graphics.presentScene(impl->activeScene);
        }
    }

    Window& Engine::window(){

        return impl->window;
    }

    ResourceSubsystem& Engine::resources(){

        return impl->resources;
    }

    Scene& Engine::scene(){

        return impl->activeScene;
    }

    AudioSubsystem& Engine::audio(){

        return impl->audio;
    }

    TimeSubsystem& Engine::time(){

        return impl->time;
    }

    InputSubsystem& Engine::input(){

        return impl->input;
    }

    SharedData& Engine::globalContext(){

        return impl->sharedData;
    }
}   