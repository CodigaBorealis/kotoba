#pragma once
#include <functional>
#include <memory>
#include "Kotoba/Window/Window.hpp"
#include "Kotoba/Time/Types.hpp"
namespace Kotoba{

    class ResourceSubsystem;
    class Scene;
    class AudioPlayer;
    class EventDispatcher;
    class Clock;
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
        //Lifecycle function
        void run(const std::function<void(Seconds dt)>& updateCallback = {}, Seconds updateInterval = Seconds{0});

        Window& window();
        ResourceSubsystem& resources();
        Scene& scene();
        AudioPlayer& audio();
        Clock& clock();
        EventDispatcher& dispatcher();
        SharedData& globalContext();
        
        private:

        struct Impl;

        std::unique_ptr<Impl> impl;
    };
}