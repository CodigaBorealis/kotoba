#pragma once
#include <vector>
namespace Kotoba{

        class PointerHitTester;
        class EventDispatcher;
        class Scene;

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

        void process(Scene& scene,const std::vector<InputDevice::Event>& events);

        private:

        PointerHitTester& hitTester;
        EventDispatcher& dispatcher;
    };
}