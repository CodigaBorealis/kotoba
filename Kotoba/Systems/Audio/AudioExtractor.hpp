#pragma once
#include "Types.hpp"
#include <vector>

namespace Kotoba{

    struct ResourceManager;

    class Scene;

    class AudioExtractor{

        public:
        
        constexpr AudioExtractor(ResourceManager& resources)
            :
            resources(resources)
            {}

            std::vector<AudioCommand> collectAudioCommands(Scene* scene);

        private:
        
        ResourceManager& resources;
    };      
}   
