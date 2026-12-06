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

}