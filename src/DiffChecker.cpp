#include "Kotoba/Systems/Scene/Diffchecker.hpp"
#include "Kotoba/Components/AudioComponents.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include <raylib.h>
#include <unordered_set>

namespace Kotoba{
    /**
    - Collects all resource IDs referenced by entities in a scene across
    - texture, text, music, and sound components.
    - @param scene Pointer to the Scene to inspect.
    - @return Set of ResourceID values required by the scene, or an empty
    - set if scene is null.
    */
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
    /**
    - Computes the set of resource IDs present in the current scene that
    - can be candidate-unloaded when transitioning to an incoming scene.
    - @param current Pointer to the currently active Scene.
    - @param incoming Pointer to the incoming Scene.
    - @return Set of ResourceID values from the current scene, or an empty
    - set if current is null.
    */
    std::unordered_set<ResourceID> Diffchecker::getDiff(Scene* current, Scene* incoming){

        if(!current) return {};

        std::unordered_set<ResourceID> currentResources = collectRequiredResources(current);

        if(!incoming) return currentResources;

        std::unordered_set<ResourceID> incomingResources = collectRequiredResources(incoming);

        std::unordered_set<ResourceID> diff{};
        
        for(auto id : currentResources){

            if(!incomingResources.contains(id)) diff.insert(id);
        }

        return diff;
    }    
}