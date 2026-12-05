#include "Kotoba/Systems/Input/InputEventCollector.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include <unordered_set>

namespace Kotoba{

    std::vector<InputDevice::Event> InputEventCollector::collect(Scene& scene, Vec2f renderTargetOffset, f32 scale){

        inpt.update(renderTargetOffset, scale);

        std::vector<InputDevice::Event> frameEvents{};
        std::unordered_set<InputDevice::InputSignal> watchedSignals{};

        const auto& currentState = inpt.getEvent();
        const Vec2f currentMousePos = currentState.mousePosition;

         scene.forEachEntity([&](Scene::Entity entity){

            auto* comp = scene.get<InputComponent>(entity);

            if(!comp) return;

            if(!comp->eventQueue.empty()){

                frameEvents.insert(frameEvents.end(), std::make_move_iterator(comp->eventQueue.begin()), std::make_move_iterator(comp->eventQueue.end()));

                comp->eventQueue.clear();
            }

            for(const auto& signal : comp->watchedSignals){

                watchedSignals.insert(signal);
            }
        });

        for(const auto& signal : watchedSignals){

            InputDevice::ButtonState buttonState{};

            if(inpt.isPressed(signal)){

                buttonState.state = InputDevice::InputState::Pressed;

            }else if(inpt.isReleased(signal)){

                buttonState.state = InputDevice::InputState::Released;

            }else if(inpt.isDown(signal)){

                buttonState.state = InputDevice::InputState::Down;

            }else{

                buttonState.state = InputDevice::InputState::Up;
            }

            if(currentState.signal == signal){

                buttonState.heldDuration = currentState.buttonState.heldDuration;
                buttonState.clicked = currentState.buttonState.clicked;
            }

            if(buttonState.state != InputDevice::InputState::Up || buttonState.clicked){

                InputDevice::Event event{};
                event.signal = signal;
                event.buttonState = buttonState;
                event.mousePosition = currentMousePos;
                event.mouseDelta = currentState.mouseDelta;

                frameEvents.push_back(std::move(event));
            }
        }

        return frameEvents;
    }

}