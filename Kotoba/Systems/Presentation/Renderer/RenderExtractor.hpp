#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Types.hpp"
#include <vector>

namespace Kotoba{

    struct ResourceManager;

    class Scene;

    class RenderExtractor{

        public:
        
        constexpr RenderExtractor(ResourceManager& resources)
            :
            resources(resources)
            {}

        std::vector<DrawCommand> collectDrawCommands(Scene* scene);//Extracts rendering data from the entities inside a scene
        
        private:
                
        ResourceManager& resources;
        usize previousBatchSize{0};
    };      
}   
