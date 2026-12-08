#include "Kotoba/Core/Engine.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Input/InputSubsystem.hpp"
#include "Kotoba/Systems/Persistency/PersistencySubsystem.hpp"
#include "Kotoba/Systems/Platform/PlatformSubsystem.hpp"
#include "Kotoba/Systems/Resources/ResourceSubsystem.hpp"
#include "Kotoba/Systems/Audio/AudioSubsystem.hpp"
#include "Kotoba/Systems/Presentation/PresentationSubsystem.hpp"
#include "Kotoba/Systems/Scene/SceneSubsystem.hpp"
#include "Kotoba/Systems/Time/TimeSubsystem.hpp"

namespace Kotoba{

    struct Engine::Impl{
        /**
        - Initializes engine subsystems in dependency order using the provided
        - configuration.
        - @param config Engine configuration containing window and project settings.
        */
        explicit Impl(const EngineConfig& config)
            :
            window(config.window),
            resources(config.projectRoot),
            graphics(window, resources.resources(), config.renderer),
            scene(resources.resources(), resources.filesystem(), config.scene),
            audio(resources.resources()),
            persistency(resources.filesystem(), platform.systemClock())
            {}

        PlatformSubsystem platform;
        Window window;
        ResourceSubsystem resources;
        PresentationSubsystem graphics;
        AudioSubsystem audio;
        SceneSubsystem scene;
        InputSubsystem input;
        PersistencySubsystem persistency;
        TimeSubsystem time;
    };
    /**
    - Constructs an Engine instance with the given configuration.
    - @param config Configuration parameters for initializing the engine.
    */
    Engine::Engine(const EngineConfig& config)
        :
        impl(std::make_unique<Impl>(config))
        {}

    Engine::~Engine() = default;
        /**
        * Runs the engine until the window is closed. Each frame processes time,
        * input, fixed updates, audio, and presentation.
        * @param updateCallback Optional callback executed at a fixed timestep.
        * Receives the fixed delta time in seconds.
        * If empty, no fixed updates are performed.
        * @param updateInterval Time interval between fixed updates, in seconds.
        * Defaults to 1/60 second (60 updates per second).
        * @param maxUpdatesPerFrame Maximum number of fixed updates allowed per
        * rendered frame. Prevents excessive catch-up
        * updates when the engine falls behind.
        * Defaults to 5.
        * @note If the maximum number of updates is reached, remaining accumulated
        * time is carried over to subsequent frames.
        * @throws TimeException If an update callback is provided with an invalid
        * (zero or negative) update interval.
        */
    void Engine::run(const std::function<void(Seconds dt)>& updateCallback, Seconds updateInterval, u32 maxUpdatesPerFrame){
        
        if(!impl->scene.activeScene()) return;

        if(updateCallback && updateInterval <= Seconds{0}) throw Kotoba::TimeException("Update interval must be positive", ErrorCode::InvalidArgument);

        u32 updates{0};

        if(updateCallback) impl->time.setUpdateInterval(updateInterval);

        while(!impl->window.shouldClose()){

            impl->time.update();

            impl->input.update(impl->scene.activeScene(), impl->graphics.renderer().renderOffset(), impl->graphics.renderer().scale(), impl->graphics.renderer().camera());

            updates = 0;

            while(updateCallback && impl->time.shouldUpdate() && updates < maxUpdatesPerFrame){

                updateCallback(impl->time.fixedDeltaTime());

                impl->time.consumeUpdate();
                
                updates++;
            }

            impl->audio.manageAudio(impl->scene.activeScene());

            impl->graphics.presentScene(impl->scene.activeScene());
        }
    }
    /**
    - Returns a reference to the engine's window.
    - @return Reference to the Window instance.
    */
    Window& Engine::window(){

        return impl->window;
    }
    /**
    - Returns a reference to the resource subsystem.
    - @return Reference to the ResourceSubsystem instance.
    */
    ResourceSubsystem& Engine::resources(){

        return impl->resources;
    }
    /**
    - Returns a reference to the scene subsystem.
    - @return Reference to the SceneSubsystem instance.
    */
    SceneSubsystem& Engine::scene(){

        return impl->scene;
    }
    /**
    - Returns a reference to the audio subsystem.
    - @return Reference to the AudioSubsystem instance.
    */
    AudioSubsystem& Engine::audio(){

        return impl->audio;
    }
    /**
    - Returns a reference to the time subsystem.
    - @return Reference to the TimeSubsystem instance.
    */
    TimeSubsystem& Engine::time(){

        return impl->time;
    }
    /**
    - Returns a reference to the input subsystem.
    - @return Reference to the InputSubsystem instance.
    */
    InputSubsystem& Engine::input(){

        return impl->input;
    }
    /**
    - Returns a reference to the shared persistent data store.
    - @return Reference to the SharedData global context.
    */
    PersistencySubsystem& Engine::persistency(){

        return impl->persistency;
    }

    PlatformSubsystem& Engine::os(){

        return impl->platform;
    }
}   