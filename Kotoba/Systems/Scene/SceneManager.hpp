#pragma once
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Scene/Diffchecker.hpp"
#include <unordered_map>

namespace Kotoba{

    class ResourceManager;

    class SceneManager{

        public:

        explicit SceneManager(ResourceManager& resources)
            :
            resources(resources)
            {}

        void create(std::string name);
        Scene& get(const std::string& name);
        void activate(const std::string& name);
        void erase(const std::string& name);
        void deactivateCurrentScene();//to avoid crashing if the resources are still being used

        void add(const std::string& name, Scene scene);

        //Since current may be nullptr between changes the other subsystems should skip doing anything until it has a valid scene
        Scene* currentScene(){

            return current;
        }

        const std::unordered_map<std::string, Scene>& scenes() const{

            return storage;
        }

        std::unordered_map<std::string, Scene>& scenes(){

            return storage;
        }

        private:

        Diffchecker diffChecker;
        ResourceManager& resources;
        Scene* current;
        std::unordered_map<std::string, Scene> storage{};
        
    };
}