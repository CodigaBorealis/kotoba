#include "Kotoba/Systems/Scene/SceneManager.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/ResourceLoader.hpp"

namespace Kotoba{

    void SceneManager::create(std::string name){

        if(storage.contains(name)) throw Kotoba::SceneException("There is already a scene with this name: " + name, ErrorCode::SceneCreationFailed);

        storage.try_emplace(std::move(name));
    }

    Scene& SceneManager::get(const std::string& name){

        auto it = storage.find(name);

        if(it == storage.end()) throw SceneException("Scene not found: " + name,ErrorCode::NullPointerException);

        return it->second;
    }

    void SceneManager::activate(const std::string& name){

        auto& newScene = get(name);

        if(current == &newScene) return;

        deactivateCurrentScene();

        current = &newScene;
    }

    void SceneManager::erase(const std::string& name){

        auto it = storage.find(name);

        if(it == storage.end())   throw SceneException("Scene not found: " + name,ErrorCode::NullPointerException);

        if(current == &it->second) current = nullptr;

        storage.erase(it);
    }

    void SceneManager::deactivateCurrentScene(){

        current = nullptr;
    }
}