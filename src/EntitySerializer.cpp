#include "Kotoba/Systems/Scene/Serialization/EntitySerializer.hpp"
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

namespace Kotoba{

    nlohmann::json EntitySerializer::serialize(Scene& scene) const{

        nlohmann::json result{

            {"resources", nlohmann::json::object()},
            {"entities", nlohmann::json::array()}
        };

        const_cast<Scene&>(scene).forEachEntity([&](Scene::Entity entity){

            nlohmann::json componentsJson = nlohmann::json::object();

            for(const auto& entry : exporters){

                entry.exportFunction(scene, entity, componentsJson);
            }

            result["entities"].push_back({

            {"id", {{"index", entity.index}, {"generation", entity.generation}}},

            {"components", std::move(componentsJson)}

            });
        });

        return result;
    }

}