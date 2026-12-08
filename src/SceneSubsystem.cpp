#include "Kotoba/Systems/Scene/SceneSubsystem.hpp"

namespace Kotoba{

    void SceneSubsystem::create(const std::string& name){

        auto previous = currentSceneName;

        manager.create(name);
        
        if(autoSwapOnCreation) swap(name);

        if(destroyPreviousOnSwap && !previous.empty()) erase(previous);
    }

    void SceneSubsystem::swap(const std::string& name){

        manager.activate(name);

        currentSceneName = name;
    }

    void SceneSubsystem::erase(const std::string& name){

        manager.erase(name);

        if(currentSceneName == name) currentSceneName.clear();
    }

    void SceneSubsystem::saveCurrent(const std::filesystem::path& outputFolder){

        if(currentSceneName.empty()) return;

        serializer.serializeScene(*manager.currentScene(), outputFolder, currentSceneName);
    }
        
    void SceneSubsystem::saveAll(const std::filesystem::path& outputFolder){

        for(auto& [name, scene] : manager.scenes()){

            serializer.serializeScene(scene, outputFolder, name);
        }
    }

    void SceneSubsystem::load(const std::filesystem::path& sceneJSON){
        
        auto previous = currentSceneName;

        auto scene = serializer.deserialize(sceneJSON);

        std::string sceneName = sceneJSON.stem();

        currentSceneName = sceneName;

        manager.add(sceneName, std::move(scene));

        if(autoSwapOnCreation) swap(sceneName);

        if(destroyPreviousOnSwap && !previous.empty()) erase(previous);
    }

}