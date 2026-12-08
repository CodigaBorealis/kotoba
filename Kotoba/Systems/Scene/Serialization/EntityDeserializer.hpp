#pragma once
#include "Kotoba/Core/Concepts.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include <functional>
#include <nlohmann/json.hpp>
#include <unordered_map>

namespace Kotoba{

    class EntityDeserializer{

        public:

        Scene deserialize(const nlohmann::json& sceneJson) const;
        
        using ComponentImporter = std::function<void(Scene&, Scene::Entity, const nlohmann::json& compJson)>;

        template<ComponentType T>

        void registerComponent(std::string name){

            importers.emplace(std::move(name), [](Scene& scene, Scene::Entity entity, const nlohmann::json& compJson){

                T component{};

                compJson.get_to(component);

                scene.add<T>(entity, std::move(component));
            });
        }

        private:

        std::unordered_map<std::string, ComponentImporter> importers{};
    };
}