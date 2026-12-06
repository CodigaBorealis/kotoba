#include "Kotoba/Systems/Input/InputEventProcessor.hpp"
#include "Kotoba/Systems/Input/EventDispatcher.hpp"
#include "Kotoba/Systems/Input/PointerHitTester.hpp"
#include "Kotoba/Systems/Input/Types.hpp"

namespace Kotoba{

    void InputEventProcessor::process(Scene& scene, const std::vector<InputDevice::Event>& events, const Camera& camera){

        for(const auto& event : events){

            if(auto* mouseButton = std::get_if<InputDevice::Mouse::Button>(&event.signal)){

                if(event.buttonState.state == InputDevice::InputState::Up && !event.buttonState.clicked) continue;

                if(auto target = hitTester.hitTest(scene, event.mousePosition, camera)) dispatcher.dispatchToEntity(scene, *target, event);
                    
            }else{

                dispatcher.submit(event);
            }
        }
    }

}