#include "Kotoba/Systems/Input/InputSubsystem.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include "Kotoba/Systems/Input/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include <unordered_set>

namespace Kotoba {
    /**
    - Polls hardware input, gathers queued and watched signal events from
    - entities in the active scene, and dispatches them to bound actions.
    - @param scene Pointer to the active Scene to inspect for input components.
    */
    void InputSubsystem::update(Scene* scene){

        if(!scene) return;

        inpt.update();

        std::vector<InputDevice::Event> frameEvents{};
        std::unordered_set<InputDevice::InputSignal> watchedSignals{};

        const auto& currentState = inpt.getEvent();

        scene->forEachEntity([&](Scene::Entity entity) {

            auto* comp = scene->get<InputComponent>(entity);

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

                buttonState.heldDuration =
                    currentState.buttonState.heldDuration;

                buttonState.clicked =
                    currentState.buttonState.clicked;
            }

            InputDevice::Event event{};

            event.signal = signal;
            event.buttonState = buttonState;
            event.mousePosition = currentState.mousePosition;
            event.mouseDelta = currentState.mouseDelta;

            frameEvents.push_back(std::move(event));
        }

        events.submitBatch(std::move(frameEvents));
        events.dispatch();
    }

}