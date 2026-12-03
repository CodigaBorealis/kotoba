#include "Kotoba/Systems/Scene/Diffchecker.hpp"
#include "Kotoba/Components/AudioComponents.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include <raylib.h>
#include <unordered_set>

namespace Kotoba{

    std::unordered_set<ResourceID> Diffchecker::collectRequiredResources(Scene* scene){

        if(!scene) return {};

        std::unordered_set<ResourceID> requiredResources{};

        scene->forEachEntity([&](Scene::Entity entity){

            if(const auto* texture = scene->get<TextureComponent>(entity)){

                requiredResources.insert(texture->resourceID);

            }
            if(const auto* text = scene->get<TextComponent>(entity)){

                requiredResources.insert(text->resourceID);

            }
            if(const auto* music = scene->get<MusicComponent>(entity)){

                requiredResources.insert(music->resourceID);

            }
            if(const auto* sound = scene->get<SoundComponent>(entity)){

                requiredResources.insert(sound->resourceID);
            }
        });

        return requiredResources;
    }

    std::unordered_set<ResourceID> Diffchecker::getDiff(Scene* current, Scene* incoming){

        if(!current) return {};

        std::unordered_set<ResourceID> currentResources = collectRequiredResources(current);

        if(!incoming) return currentResources;
        
        std::unordered_set<ResourceID> incomingResources = collectRequiredResources(incoming);

        std::unordered_set<ResourceID> diff{};
        
        for(auto id : currentResources){

            if(!incomingResources.contains(id));

            diff.insert(id);
        }

        return diff;
    }    
}