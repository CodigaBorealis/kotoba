#include "Kotoba/Systems/Input/PointerHitTester.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Core/Raylib.hpp"
#include "Kotoba/Math/Constants.hpp"
#include "Kotoba/Math/Conversion.hpp"
#include "Kotoba/Math/Geometry.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Camera.hpp"
namespace Kotoba{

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
        
        
        Vec2f worldToLocal(Vec2f worldPos, const TransformComponent& transform){

            constexpr f32 kMinScale = Math::MIN_FLOAT_32;

            const f32 tx = worldPos.x - transform.position.x;
            const f32 ty = worldPos.y - transform.position.y;

            const f32 angleRad = Math::DegreesToRadians(-transform.rotation);

            const f32 cosR = std::cos(angleRad);
            const f32 sinR = std::sin(angleRad);

            const f32 rx = tx * cosR - ty * sinR;
            const f32 ry = tx * sinR + ty * cosR;

            const f32 sx = (std::abs(transform.scale.x) > kMinScale) ? transform.scale.x : kMinScale;
            const f32 sy = (std::abs(transform.scale.y) > kMinScale) ? transform.scale.y : kMinScale;

            return Vec2f{(rx / sx) + transform.origin.x,(ry / sy) + transform.origin.y};
        }
    }

    std::optional<Scene::Entity> PointerHitTester::hitTest(Scene& scene, Vec2f mousePosition, const Camera& camera){

        std::optional<Scene::Entity> result{};

        i32 highestPriority = Math::MIN_INT_32;
        
        scene.forEachEntity([&](Scene::Entity entity){

            if(!isPointerTarget(scene, entity, mousePosition, camera)) return;
            
            auto* target = scene.get<PointerTargetComponent>(entity);

            if(target->priority > highestPriority){

                highestPriority = target->priority;
                
                result = entity;
            }
            
        });

        return result;

    }

    bool PointerHitTester::isPointerTarget(Scene& scene, const Scene::Entity& entity, Vec2f mousePosition, const Camera& camera){
        
        auto* target = scene.get<PointerTargetComponent>(entity);
        auto* geometry = scene.get<GeometryComponent>(entity);

        if(!target || !target->enabled || !geometry) return false;

        const Vec2f worldPos = camera.virtualToWorld(mousePosition);

        Vec2f testPoint = worldPos;

        if(auto* transform = scene.get<TransformComponent>(entity)) testPoint = worldToLocal(worldPos, *transform);

        return contains(*geometry, testPoint);

    }

    void PointerHitTester::setCursor(InputDevice::Mouse::MousePointerStyle style){

        ::SetMouseCursor(toRaylib(style));

    }

    bool PointerHitTester::contains(const GeometryComponent& geometry, Vec2f mousePosition){

        return std::visit(Overloaded{
            [&](const Point& point){return Math::hitPoint(point, mousePosition);},
            [&](const Line& line){return Math::hitLine(line, mousePosition);},
            [&](const Circle& circle){return Math::hitCircle(circle, mousePosition);},
            [&](const Triangle& triangle){return Math::hitTriangle(triangle, mousePosition);},
            [&](const Rectangle& rectangle){return Math::hitRectangle(rectangle, mousePosition);},
            [&](const Ellipse& ellipse){return Math::hitEllipse(ellipse, mousePosition);},
            [&](const Polygon& polygon){return Math::hitRegularPolygon(polygon, mousePosition);},
                }, geometry.data
            );
    }

    void PointerHitTester::updateCursor(Scene& scene, const Vec2f& mousePos, const Camera& camera){

        auto hoverStyle = InputDevice::Mouse::MousePointerStyle::Default;

        if(auto hoveredTarget = hitTest(scene, mousePos, camera)){

            if(auto* pointerModifier = scene.get<PointerModifierComponent>(*hoveredTarget)) hoverStyle = pointerModifier->style;
            
        }

        setCursor(hoverStyle);

    }

    void PointerHitTester::updateHover(Scene &scene, Vec2f mousePosition, const Camera& camera){

        previousHoveredTarget = currentHoveredTarget;

        currentHoveredTarget = hitTest(scene, mousePosition, camera);

        if(previousHoveredTarget == currentHoveredTarget) return;

        if(previousHoveredTarget){

            //Generate onLeave event
        }

        if(currentHoveredTarget){

            //Generate onEnter event
        }
    }
}