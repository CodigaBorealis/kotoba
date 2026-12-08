#include "Kotoba/Systems/Scene/Serialization/EntityDeserializer.hpp"

namespace Kotoba{

    Scene EntityDeserializer::deserialize(const nlohmann::json& sceneJson) const{

        Scene scene{};

        if(!sceneJson.contains("entities") || !sceneJson.at("entities").is_array()) return scene;

        for(const auto& entityEntry : sceneJson.at("entities")){

            Scene::Entity entity = scene.create();

            if(!entityEntry.contains("components") || !entityEntry.at("components").is_object()) continue;

            const auto& componentsObject = entityEntry.at("components");

            for(auto it = componentsObject.begin(); it != componentsObject.end(); ++it){{

                const std::string& componentName = it.key();
                const nlohmann::json& componentJson = it.value();

                auto importedIt = importers.find(componentName);

                if(importedIt == importers.end()) continue;

                importedIt->second(scene, entity, componentJson);
            }}
        }

        return scene;
    }
}