#pragma once
#include "Kotoba/Systems/Input/EventDispatcher.hpp"
#include "Kotoba/Systems/Input/InputEventCollector.hpp"
#include "Kotoba/Systems/Input/InputEventProcessor.hpp"
#include "Kotoba/Systems/Input/PointerHitTester.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"

namespace Kotoba{

    class GeometryComponent;

    class InputSubsystem{

        public:
        
        void update(Scene* scene, Vec2f renderTargetOffset, f32 virtualScale, const Camera& camera);

        constexpr EventDispatcher& dispatcher(){

            return events;
        }

        constexpr PointerHitTester& hitTester(){

            return hitTest;
        }

        constexpr InputEventCollector& inputEvents(){

            return collector;
        }
 
        private:

        PointerHitTester hitTest{};
        InputEventCollector collector{};
        EventDispatcher events{};
        InputEventProcessor processor{hitTest, events};
    };
}