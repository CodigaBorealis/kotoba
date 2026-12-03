#pragma once

#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include <unordered_set>
namespace Kotoba{

    class Scene;
    class Diffchecker{

        public:

        std::unordered_set<ResourceID> getDiff(Scene* current, Scene* incoming);

        private:

        std::unordered_set<ResourceID> collectRequiredResources(Scene* scene);
    };

}