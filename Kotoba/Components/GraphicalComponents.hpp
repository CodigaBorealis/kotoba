#pragma once
#include "Kotoba/Core/Resources.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include <string>
#include <variant>

namespace Kotoba{
 
    /*
    *Represents a component that can be tinted by an rgba color
    */

    struct ColorComponent{

        constexpr ColorComponent() = default;
        
        constexpr ColorComponent(Color data)
            :
            data(data)
            {}
            
        Color data{255, 255, 255, 255};
    };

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

    using GeometryVariant = std::variant<Point, Line, Circle, Rectangle, Ellipse, Polygon>;

    /*
    *Represents a component that can hold a drawable primitive geometrical shape
    *Supports Point, Line, Circle, Rectangle, Ellipse and Polygon
    */

    struct GeometryComponent{
    
        GeometryVariant data{};
    };

    /*
    *Represents a component that can hold a drawable texture
    */

    struct TextureComponent{

        ResourceID resourceID{0};
    };

    /*
    *Represents a component that can hold drawable text
    */

    struct TextComponent{
        
        std::string text{"Text"};
        f32 fontSize{24};
        f32 spacing{1};
        ResourceID resourceID{0};
    };

    /*
    *Represents a component that can hold specific additional drawing instructions
    */

    struct RenderStyleComponent{

        enum class RenderStyle{

            Fill,
            Outline
        };

        constexpr RenderStyleComponent() = default;

        constexpr RenderStyleComponent(RenderStyle style, Color color)
            :
            style(style),
            color(color)
            {}

        RenderStyle style{RenderStyle::Fill};
        Color color{255, 255, 255, 255};
    };

    template<> inline constexpr bool IsComponent<ColorComponent> = true;
    template<> inline constexpr bool IsComponent<TransformComponent> = true;
    template<> inline constexpr bool IsComponent<GeometryComponent> = true;
    template<> inline constexpr bool IsComponent<TextureComponent> = true;
    template<> inline constexpr bool IsComponent<TextComponent> = true;
    template<> inline constexpr bool IsComponent<RenderStyleComponent> = true;


}