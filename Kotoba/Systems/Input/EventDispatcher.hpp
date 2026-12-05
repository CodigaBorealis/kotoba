#pragma once
#include "Kotoba/Systems/Input/Types.hpp"
#include <memory>
#include <vector>

namespace Kotoba{

    class EventDispatcher{

        public:

        EventDispatcher();
        ~EventDispatcher();

        void bind(InputDevice::Condition condition, InputDevice::Action action);

        void submit(InputDevice::Event event);
        void submitBatch(std::vector<InputDevice::Event> events);
        void dispatch();
        void dispatchToEntity(Scene& scene, Scene::Entity entity,const InputDevice::Event& event);

        private:

        struct Impl;

        std::unique_ptr<Impl> impl;

    };

    namespace InputConditions{

        namespace Detail{

            inline const InputDevice::ButtonState* findButtonState(const InputDevice::Event& event, const InputDevice::InputSignal& signal){

                if(event.signal != signal) return nullptr;

                return &event.buttonState;
            }
        }

        inline InputDevice::Condition SignalPressed(InputDevice::InputSignal signal){

        return [signal = std::move(signal)](const InputDevice::Event& event){

            const auto* state = Detail::findButtonState(event, signal);

            return state && state->state == InputDevice::InputState::Pressed;
        };
    }

        inline InputDevice::Condition SignalDown(InputDevice::InputSignal signal){

            return [signal = std::move(signal)](const InputDevice::Event& event){

                const auto* state = Detail::findButtonState(event, signal);

                return state && (state->state == InputDevice::InputState::Pressed || state->state == InputDevice::InputState::Down);
            };
        }

        inline InputDevice::Condition SignalReleased(InputDevice::InputSignal signal){

            return [signal = std::move(signal)](const InputDevice::Event& event){
                
                const auto* state = Detail::findButtonState(event, signal);
                
                return state && state->state == InputDevice::InputState::Released;
            };
        }

        inline InputDevice::Condition SignalHeld(InputDevice::InputSignal signal, Seconds holdtime){

            return [signal = std::move(signal), holdtime](const InputDevice::Event& event){

                const auto* state = Detail::findButtonState(event, signal);

                return state && (state->state == InputDevice::InputState::Pressed || state->state == InputDevice::InputState::Down) && state->heldDuration >= holdtime;
            };
        }
            //Logical Combinators
            inline InputDevice::Condition And(InputDevice::Condition c1, InputDevice::Condition c2){

                return [c1, c2](const InputDevice::Event& event){

                    return c1(event) && c2(event);
                };
            }

            inline InputDevice::Condition Or(InputDevice::Condition c1, InputDevice::Condition c2){

                return [c1, c2](const InputDevice::Event& event){

                    return c1(event) || c2(event);
                };
            }

            inline InputDevice::Condition Not(InputDevice::Condition c){

                return [c](const InputDevice::Event& event){
                    
                    return !c(event);
                };
            }
        }
}