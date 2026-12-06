#pragma once
#include <functional>
#include <memory>
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Systems/Time/Types.hpp"
namespace Kotoba{

    class Window;
    class ResourceSubsystem;
    class SceneSubsystem;
    class AudioSubsystem;
    class InputSubsystem;
    class TimeSubsystem;
    class PersistencySubsystem;
    class PlatformSubsystem;

    struct EngineConfig{

        std::filesystem::path projectRoot{};
        WindowConfig window{};
        RenderConfig renderer{};
        SceneConfig scene{};
    };

    class Engine{

        public:

        explicit Engine(const EngineConfig& config);
        ~Engine();

        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;
        Engine(Engine&&) = delete;
        Engine& operator=(Engine&&) = delete;

        void run(const std::function<void(Seconds dt)>& updateCallback = {}, Seconds updateInterval = Seconds{1.0 / 60.0}, u32 maxUpdatesPerFrame = 5);

        Window& window();
        ResourceSubsystem& resources();
        SceneSubsystem& scene();
        AudioSubsystem& audio();
        InputSubsystem& input();
        TimeSubsystem& time();
        PersistencySubsystem& persistency();
        PlatformSubsystem& os();

        private:

        struct Impl;

        std::unique_ptr<Impl> impl;
    };
}