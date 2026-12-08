#include "Kotoba/Systems/Scene/SceneManager.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/ResourceLoader.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include <unordered_set>

namespace Kotoba{
    /**
    - Creates a new scene in storage under the specified name.
    - @param name Unique name for the scene being created.
    - @throws SceneException If a scene with the same name already exists.
    */
    void SceneManager::create(std::string name){

        if(storage.contains(name)) throw Kotoba::SceneException("There is already a scene with this name: " + name, ErrorCode::SceneCreationFailed);
        
        storage.try_emplace(std::move(name));
    }
    /**
    - Retrieves a reference to a stored scene by name.
    - @param name Name of the scene to look up.
    - @return Reference to the matching Scene instance.
    - @throws SceneException If no scene with the given name is found.
    */
    Scene& SceneManager::get(const std::string& name){

        auto it = storage.find(name);

        if(it == storage.end()) throw SceneException("Scene not found: " + name,ErrorCode::NullPointerException);

        return it->second;
    }
    /**
    - Switches the active scene to the scene matching the given name and
    - unloads resources present in the previous scene that are not needed
    - by the new scene.
    - @param name Name of the scene to activate.
    - @note Does nothing if the target scene is already active.
    - @throws SceneException If no scene with the given name exists.
    */
    void SceneManager::activate(const std::string& name){

        auto& newScene = get(name);
        
        if(current == &newScene) return;

        auto diff = diffChecker.getDiff(current, &newScene);

        current = &newScene;

        for(auto id : diff){

            resources.unload(id);
        }
    }
    /**
    - Removes a scene from storage by name, clearing the active pointer if
    - the erased scene is currently active.
    - @param name Name of the scene to erase.
    - @throws SceneException If no scene with the given name exists.
    */
    void SceneManager::erase(const std::string& name){

        auto it = storage.find(name);

        if(it == storage.end())   throw SceneException("Scene not found: " + name,ErrorCode::NullPointerException);

        if(current == &it->second) current = nullptr;

        storage.erase(it);
    }
    /**
    - Clears the active scene pointer without unloading resources or
    - removing the scene from storage.
    */
    void SceneManager::deactivateCurrentScene(){

        current = nullptr;
    }

    void SceneManager::add(const std::string& name, Scene scene){

        if(storage.contains(name)) throw Kotoba::SceneException("There is already a scene with this name: " + name, ErrorCode::SceneCreationFailed);
        
        storage[name] = std::move(scene);
    }
}