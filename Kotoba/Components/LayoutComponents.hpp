#pragma once
#include "Kotoba/Systems/Presentation/Layout/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Math/Vec.hpp"
#include <vector>

namespace Kotoba{

    struct LayoutComponent{

        Anchor anchor{Anchor::TopLeft};

        Vec2f offset{0, 0};

    };

    struct VerticalLayoutComponent{

        std::vector<Scene::Entity> children{};

        f32 spacing{5};
    };

    struct HorizontalLayoutComponent{

        std::vector<Scene::Entity> children{};

        f32 spacing{5};
    };

    struct GridLayoutComponent{

        std::vector<Scene::Entity> children{};

        u32 elementsPerRow{5};

        f32 spacingX{5};
        f32 spacingY{5};
    };

    template<> inline constexpr bool IsComponent<LayoutComponent> = true;
    template<> inline constexpr bool IsComponent<VerticalLayoutComponent> = true;
    template<> inline constexpr bool IsComponent<HorizontalLayoutComponent> = true;
    template<> inline constexpr bool IsComponent<GridLayoutComponent> = true;

}