#pragma once
#include "Kotoba/Systems/Input/PrimitiveInput.hpp"

namespace Kotoba{

    class PointerHitTester;

    class InputEventCollector{

        public:

        std::vector<InputDevice::Event> collect(Scene& scene, Vec2f renderTargetOffset, f32 scale);

        constexpr Input& input(){

            return inpt;
        }

        private:

        Input inpt;

    };
}