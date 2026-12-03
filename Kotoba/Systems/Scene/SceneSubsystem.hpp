#pragma once
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Scene/SceneManager.hpp"

namespace Kotoba{

    class ResourceManager;

    class SceneSubsystem{

        public:

        explicit constexpr SceneSubsystem(ResourceManager& resources)
            :
            manager(resources)
            {}

        void create(const std::string& name);
        void swap(const std::string& name);
        void erase(const std::string& name);

        Scene* activeScene(){

            if(!manager.currentScene()) throw Kotoba::SceneException("There is no active scene, use swap after creating your scene", ErrorCode::NullPointerException);

            return manager.currentScene();
        }

        private:

        std::string currentSceneName{};
        SceneManager manager;
    };
}