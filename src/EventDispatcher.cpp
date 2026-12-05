#include "Kotoba/Systems/Input/EventDispatcher.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include "Kotoba/Systems/Input/Types.hpp"
#include <vector>
namespace Kotoba{

    struct EventDispatcher::Impl{

        struct Binding{

            InputDevice::Condition condition{};
            InputDevice::Action action{};
        };

        std::vector<Binding> bindings{};
        std::vector<InputDevice::Event> queue{};    

    };

    EventDispatcher::EventDispatcher()
        :
        impl(std::make_unique<Impl>())
        {}
    
    EventDispatcher::~EventDispatcher() = default;
    /**
    - Registers a new condition and action binding.
    - @param condition Predicate evaluated against incoming input events.
    - @param action Callback invoked when condition returns true.
    */
    void EventDispatcher::bind(InputDevice::Condition condition, InputDevice::Action action){

        impl->bindings.push_back({std::move(condition), std::move(action)});
    }
    /**
    - Enqueues a single input event for later dispatch.
    - @param event Input event to append to the queue.
    */
    void EventDispatcher::submit(InputDevice::Event event){

        impl->queue.push_back(std::move(event));    
    }   
    /**
    - Enqueues multiple input events for later dispatch.
    - @param events Vector of input events to move into the queue.
    */
    void EventDispatcher::submitBatch(std::vector<InputDevice::Event> events){

        if(events.empty()) return;

        impl->queue.insert(impl->queue.end(), std::make_move_iterator(events.begin()), std::make_move_iterator(events.end()));

    }
    /**
    - Swaps out and processes all queued input events against registered
    - bindings.
    */
    void EventDispatcher::dispatch(){

        std::vector<InputDevice::Event> events{};

        events.swap(impl->queue);
        
        for(const auto& event : events){

            for(const auto& binding : impl->bindings){

                if(binding.condition && binding.condition(event)){

                    if(!binding.action) continue;

                    binding.action(event);
                }
            }
        }
    }

    void EventDispatcher::dispatchToEntity(Scene& scene, Scene::Entity entity,const InputDevice::Event& event){

        auto* input = scene.get<InputComponent>(entity);

        if(!input) return;

        for(const auto& binding : input->bindings){

            if(!binding.condition || ! binding.action) continue;

            if(binding.condition(event)) binding.action(event);
        }

    }
}