#pragma once
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Input/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"

namespace Kotoba{

    class GeometryComponent;
    struct Camera;
    class PointerHitTester{

        public:

        void updateCursor(Scene& scene, const Vec2f& mousePos, const Camera& camera);

        std::optional<Scene::Entity> hitTest(Scene& scene, Vec2f mousePosition, const Camera& camera);

        void updateHover(Scene& scene, Vec2f mousePosition, const Camera& camera);

         std::optional<Scene::Entity> hoveredTarget() const{

            return currentHoveredTarget;
         }

        private:

        bool isPointerTarget(Scene& scene, const Scene::Entity& entity, Vec2f mousePosition, const Camera& camera);

        void setCursor(InputDevice::Mouse::MousePointerStyle style);

        
        template <class... Ts>
        struct Overloaded : Ts...{
            using Ts::operator()...;
        };

        bool contains(const GeometryComponent& geometry, Vec2f position);

        std::optional<Scene::Entity> currentHoveredTarget{};
        std::optional<Scene::Entity> previousHoveredTarget{};

    };
}