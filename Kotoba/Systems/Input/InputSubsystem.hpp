#pragma once
#include "Kotoba/Systems/Input/EventDispatcher.hpp"
#include "Kotoba/Systems/Input/PrimitiveInput.hpp"
#include "Kotoba/Systems/Input/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"

namespace Kotoba{

    class GeometryComponent;

    class InputSubsystem{

        public:
        
        void update(Scene* scene, Vec2f renderTargetOffset, f32 virtualScale);

        Input& input(){

            return inpt;
        }

        EventDispatcher& dispatcher(){

            return events;
        }

        private:
        template <class... Ts>
        struct Overloaded : Ts...{
            using Ts::operator()...;
        };

        std::optional<Scene::Entity> hitTest(Scene& scene, const Vec2f mousePosition);

        bool contains(const GeometryComponent& geometry, const Vec2f position);

        bool isPointerTarget(Scene& scene, const Scene::Entity& entity, Vec2f mousePosition);

        void setCursor(InputDevice::Mouse::MousePointerStyle style);

        Input inpt;
        EventDispatcher events;
        std::optional<Scene::Entity> previousHoveredTarget{};
    };
}