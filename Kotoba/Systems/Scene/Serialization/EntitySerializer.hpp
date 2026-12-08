#pragma once
#include "Kotoba/Core/Concepts.hpp"
#include "Kotoba/Systems//Scene/Scene.hpp"
#include <functional>
#include <nlohmann/json.hpp>
#include <vector>

namespace Kotoba{

    class EntitySerializer{

        public:

        using ComponentExporter = std::function<void(const Scene&, Scene::Entity, nlohmann::json& componentsJson)>;

        template<ComponentType T>

        void registerComponent(std::string name){

            exporters.push_back(ExporterEntry{

                .name = std::move(name),
                .exportFunction = {}
            });

            auto& entry = exporters.back();

            entry.exportFunction = [key = entry.name](const Scene& scene, Scene::Entity entity, nlohmann::json& componentsJson){

                if(const T* comp = scene.get<T>(entity)) componentsJson[key] = *comp;
            };
        }

        nlohmann::json serialize(Scene& scene) const;
        
        private:

        struct ExporterEntry{

            std::string name{};
            ComponentExporter exportFunction{};
        };

        std::vector<ExporterEntry> exporters{};
    };
}