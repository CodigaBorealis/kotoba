#pragma once
#include <functional>
#include <memory>
#include "Kotoba/Systems/Window/Window.hpp"
#include "Kotoba/Systems/Time/Types.hpp"
namespace Kotoba{

    class ResourceSubsystem;
    class SceneSubsystem;
    class AudioSubsystem;
    class InputSubsystem;
    class TimeSubsystem;
    class SharedData;

    struct EngineConfig{

        std::filesystem::path projectRoot{};
        Window::Config windowConfig{};
    };

    class Engine{

        public:

        explicit Engine(const EngineConfig& config);
        ~Engine();

        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;
        Engine(Engine&&) = delete;
        Engine& operator=(Engine&&) = delete;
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
        void run(const std::function<void(Seconds dt)>& updateCallback = {}, Seconds updateInterval = Seconds{1.0 / 60.0}, u32 maxUpdatesPerFrame = 5);

        Window& window();
        ResourceSubsystem& resources();
        SceneSubsystem& scene();
        AudioSubsystem& audio();
        InputSubsystem& input();
        TimeSubsystem& time();
        SharedData& globalContext();
        
        private:

        struct Impl;

        std::unique_ptr<Impl> impl;
    };
}