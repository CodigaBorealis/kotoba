#include "Kotoba/Systems/Input/InputSubsystem.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include <raylib.h>
namespace Kotoba {

    /**
    - Polls hardware input, gathers queued and watched signal events from
    - entities in the active scene, and dispatches them to bound actions.
    - @param scene Pointer to the active Scene to inspect for input components.
    */
    void InputSubsystem::update(Scene* scene, Vec2f renderTargetOffset, f32 scale, const Camera& camera){

        if(!scene) return;

        auto frameEvents = collector.collect(*scene, renderTargetOffset, scale);

        const auto mousePosition = collector.input().getEvent().mousePosition;

        hitTest.updateHover(*scene, mousePosition, camera);
        
        hitTest.updateCursor(*scene, mousePosition, camera);

        processor.process(*scene, frameEvents, camera);
        
        events.dispatch();
    }
}