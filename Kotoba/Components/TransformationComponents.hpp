#pragma once
#include "Kotoba/Math/Vec.hpp"
namespace Kotoba{
    
    /*
    *Represents a component that can be transformed in space
    */

    struct TransformComponent{

        constexpr TransformComponent() = default;

        constexpr TransformComponent(Vec2f position, Vec2f scale, f32 rotation)
            :
            position(position),
            scale(scale),
            rotation(rotation)
            {}
        
        Vec2f position{0, 0};
        Vec2f scale{1.0f, 1.0f};
        Vec2f origin{0, 0};
        f32 rotation{0};
    };

    template<> inline constexpr bool IsComponent<TransformComponent> = true;

}