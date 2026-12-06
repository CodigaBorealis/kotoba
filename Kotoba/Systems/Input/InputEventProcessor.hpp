#pragma once
#include <vector>
namespace Kotoba{

        class PointerHitTester;
        class EventDispatcher;
        class Scene;
        struct Camera;

        namespace InputDevice{
            
            class Event;
        }

    class InputEventProcessor{

        public:

        InputEventProcessor(PointerHitTester& hitTester, EventDispatcher& dispatcher)
            :
            hitTester(hitTester),
            dispatcher(dispatcher)
            {}

        void process(Scene& scene,const std::vector<InputDevice::Event>& events, const Camera& camera);

        private:

        PointerHitTester& hitTester;
        EventDispatcher& dispatcher;
    };
}