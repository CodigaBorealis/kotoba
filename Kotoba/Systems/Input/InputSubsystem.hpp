#pragma once
#include "Kotoba/Systems/Input/EventDispatcher.hpp"
#include "Kotoba/Systems/Input/PrimitiveInput.hpp"

namespace Kotoba{

    class Scene;

    class InputSubsystem{

        public:
        
        void update(Scene* scene);

        Input& input(){

            return inpt;
        }

        EventDispatcher& dispatcher(){

            return events;
        }

        private:

        Input inpt;
        EventDispatcher events;
    };
}