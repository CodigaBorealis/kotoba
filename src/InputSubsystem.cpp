#include "Kotoba/Systems/Input/InputSubsystem.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Math/Constants.hpp"
#include "Kotoba/Math/Geometry.hpp"
#include "Kotoba/Systems/Input/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include <optional>
#include <raylib.h>
#include <unordered_set>
#include "Kotoba/Core/Raylib.hpp"
namespace Kotoba {

    /**
    - Polls hardware input, gathers queued and watched signal events from
    - entities in the active scene, and dispatches them to bound actions.
    - @param scene Pointer to the active Scene to inspect for input components.
    */
    void InputSubsystem::update(Scene* scene, Vec2f renderTargetOffset, f32 scale){

        if(!scene) return;

        inpt.update(renderTargetOffset, scale);

        std::vector<InputDevice::Event> frameEvents{};
        std::unordered_set<InputDevice::InputSignal> watchedSignals{};

        const auto& currentState = inpt.getEvent();
        const Vec2f currentMousePos = currentState.mousePosition;

        auto hoverStyle = InputDevice::Mouse::MousePointerStyle::Default;

        if(auto hoveredTarget = hitTest(*scene, currentMousePos)){

            if(auto* pointerModifier = scene->get<PointerModifierComponent>(*hoveredTarget)) hoverStyle = pointerModifier->style;
            
        }

        setCursor(hoverStyle);

        scene->forEachEntity([&](Scene::Entity entity){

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

        for(const auto& event : frameEvents){

            if(auto* mouseButton = std::get_if<InputDevice::Mouse::Button>(&event.signal)){

                if(event.buttonState.state != InputDevice::InputState::Up || event.buttonState.clicked){

                    if(auto target = hitTest(*scene, event.mousePosition)){

                        events.dispatchToEntity(*scene, *target, event);
                    }
                }

            }else{

                events.submit(std::move(event));
            }
        }

        events.dispatch();
    }
    
    bool InputSubsystem::contains(const GeometryComponent& geometry, const Vec2f mousePosition){

        return std::visit(
                Overloaded{
                    [&](const Point& point){return Math::hitPoint(point, mousePosition);},
                    [&](const Line& line){return Math::hitLine(line, mousePosition);},
                    [&](const Circle& circle){return Math::hitCircle(circle, mousePosition);},
                    [&](const Triangle& triangle){return Math::hitTriangle(triangle, mousePosition);},
                    [&](const Rectangle& rectangle){return Math::hitRectangle(rectangle, mousePosition);},
                    [&](const Ellipse& ellipse){return Math::hitEllipse(ellipse, mousePosition);},
                    [&](const Polygon& polygon){return Math::hitRegularPolygon(polygon, mousePosition);},
                },
                geometry.data
            );
    }

    std::optional<Scene::Entity> InputSubsystem::hitTest(Scene& scene,Vec2f mousePosition){

        std::optional<Scene::Entity> result{};

        i32 highestPriority = Math::MIN_INT_32;
        
        scene.forEachEntity([&](Scene::Entity entity){

            if(!isPointerTarget(scene, entity, mousePosition)) return;
            
            auto* target = scene.get<PointerTargetComponent>(entity);

            if(target->priority > highestPriority){

                highestPriority = target->priority;
                
                result = entity;
            }
            
        });

        return result;
    }
    namespace{

        constexpr ::MouseCursor toRaylib(InputDevice::Mouse::MousePointerStyle style){

            switch(style){

                case InputDevice::Mouse::MousePointerStyle::Default: return MOUSE_CURSOR_DEFAULT;
                case InputDevice::Mouse::MousePointerStyle::Arrow: return MOUSE_CURSOR_ARROW;
                case InputDevice::Mouse::MousePointerStyle::Ibeam: return MOUSE_CURSOR_IBEAM;
                case InputDevice::Mouse::MousePointerStyle::Crosshair: return MOUSE_CURSOR_CROSSHAIR;
                case InputDevice::Mouse::MousePointerStyle::PointingHand: return MOUSE_CURSOR_POINTING_HAND;
                case InputDevice::Mouse::MousePointerStyle::HorizontalResize: return MOUSE_CURSOR_RESIZE_EW;
                case InputDevice::Mouse::MousePointerStyle::VerticalResize: return MOUSE_CURSOR_RESIZE_NS;
                case InputDevice::Mouse::MousePointerStyle::DiagonalDownwardsResize: return MOUSE_CURSOR_RESIZE_NWSE;
                case InputDevice::Mouse::MousePointerStyle::DiagonalUpwardsResize: return MOUSE_CURSOR_RESIZE_NESW;
                case InputDevice::Mouse::MousePointerStyle::AllResize: return MOUSE_CURSOR_RESIZE_ALL;
                case InputDevice::Mouse::MousePointerStyle::NotAllowed: return MOUSE_CURSOR_NOT_ALLOWED;

                default: return MOUSE_CURSOR_DEFAULT;

            }
        }

        constexpr f32 kMinScale = 1e-5f;
        
        Vec2f worldToLocal(Vec2f worldPos, const TransformComponent& transform) {

        const f32 tx = worldPos.x - transform.position.x;
        const f32 ty = worldPos.y - transform.position.y;

        const f32 cosR = std::cos(-transform.rotation);
        const f32 sinR = std::sin(-transform.rotation);

        const f32 rx = tx * cosR - ty * sinR;
        const f32 ry = tx * sinR + ty * cosR;

        const f32 sx = (std::abs(transform.scale.x) > kMinScale) ? transform.scale.x : kMinScale;
        const f32 sy = (std::abs(transform.scale.y) > kMinScale) ? transform.scale.y : kMinScale;

        return Vec2f{rx / sx, ry / sy};
    }
    }

    bool InputSubsystem::isPointerTarget(Scene &scene, const Scene::Entity& entity, Vec2f mousePosition){

        auto* target = scene.get<PointerTargetComponent>(entity);
        auto* geometry = scene.get<GeometryComponent>(entity);

        if(!target || !target->enabled || !geometry) return false;

        Vec2f testPoint = mousePosition;

        if(auto* transform = scene.get<TransformComponent>(entity)) testPoint = worldToLocal(mousePosition, *transform);

        return contains(*geometry, testPoint);
    }   
    
    void InputSubsystem::setCursor(InputDevice::Mouse::MousePointerStyle style){

        ::SetMouseCursor(toRaylib(style));
    }
}