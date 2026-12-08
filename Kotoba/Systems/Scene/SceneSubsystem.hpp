#pragma once
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Scene/SceneManager.hpp"
#include "Kotoba/Systems/Scene/Serialization/SceneSerializer.hpp"

namespace Kotoba{

    class ResourceManager;
    class NativeFilesystem;

    class SceneSubsystem{

        public:

        explicit constexpr SceneSubsystem(ResourceManager& resources, NativeFilesystem& filesystem, const SceneConfig& config)
            :
            manager(resources),
            currentSceneName(std::move(config.initialScene)),
            autoSwapOnCreation(config.autoSwapOnCreation),
            destroyPreviousOnSwap(config.destroyPreviousOnSwap),
            serializer(filesystem)
            {
                if(!this->currentSceneName.empty()){

                    create(this->currentSceneName);
                }
            }
        /**
        - Creates a new scene registered under the given name.
        - @param name Unique identifier for the new scene.
        - @throws SceneException If a scene with the given name already exists.
        */
        void create(const std::string& name);

        /**
        - Activates the scene registered under the given name, unloading
        - resources no longer needed by the incoming scene.
        - @param name Name of the scene to activate.
        - @throws SceneException If no scene with the given name exists.
        */

        void swap(const std::string& name);
        /**
        - Removes an existing scene by name.
        - @param name Name of the scene to erase.
        - @throws SceneException If no scene with the given name exists.
        */
        void erase(const std::string& name);
        /**
        - Returns a pointer to the currently active scene.
        - @return Pointer to the active Scene.
        - @throws SceneException If there is no active scene.
        */

        void saveCurrent(const std::filesystem::path& outputFolder);
        
        void saveAll(const std::filesystem::path& outputFolder);

        void load(const std::filesystem::path& sceneJSON);

        Scene* activeScene(){

            if(!manager.currentScene()) throw Kotoba::SceneException("There is no active scene, use swap after creating your scene", ErrorCode::NullPointerException);

            return manager.currentScene();
        }

        const std::string& currentSceneID() const{

            return currentSceneName;
        }
        
        private:

        std::string currentSceneName{};
        bool autoSwapOnCreation{false};
        bool destroyPreviousOnSwap{false};
        SceneManager manager;
        SceneSerializer serializer;
    };
}