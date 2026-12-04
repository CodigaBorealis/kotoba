#include "Kotoba/Systems/Scene/SceneSubsystem.hpp"

namespace Kotoba{

    void SceneSubsystem::create(const std::string& name){

        manager.create(name);
    }

    void SceneSubsystem::swap(const std::string& name){

        manager.activate(name);

        currentSceneName = name;
    }

    void SceneSubsystem::erase(const std::string& name){

        manager.erase(name);
    }

}