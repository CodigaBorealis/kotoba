#pragma once
#include "Kotoba/Core/Resources.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include <string>
#include <variant>
#include <nlohmann/json.hpp>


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

    using GeometryVariant = std::variant<Point, Line, Triangle, Circle, Rectangle, Ellipse, Polygon>;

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
        Color color{255, 255, 255, 255};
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

    /*
    *Represents a component that can override the default rendering order
    */

    struct LayerComponent{

        constexpr LayerComponent() = default;

        constexpr LayerComponent(i32 layer)
            :
            layer(layer)
            {}

        i32 layer{0};
    };

    template<> inline constexpr bool IsComponent<ColorComponent> = true;
    template<> inline constexpr bool IsComponent<GeometryComponent> = true;
    template<> inline constexpr bool IsComponent<TextureComponent> = true;
    template<> inline constexpr bool IsComponent<TextComponent> = true;
    template<> inline constexpr bool IsComponent<RenderStyleComponent> = true;
    template<> inline constexpr bool IsComponent<LayerComponent> = true;


}

namespace nlohmann{

    template<>

    struct adl_serializer<Kotoba::Vec2f>{

        static void to_json(json& j, const Kotoba::Vec2f& v){

            j = json::array({v.x, v.y});
        }
        static void from_json(const json& j, Kotoba::Vec2f& vector){

            j.at(0).get_to(vector.x);
            j.at(1).get_to(vector.y);
        }
    };
    
    template<>

    struct adl_serializer<Kotoba::Vec2i>{

        static void to_json(json& j, const Kotoba::Vec2i& v){

            j = json::array({v.x, v.y});
        }
        static void from_json(const json& j, Kotoba::Vec2i& vector){

            j.at(0).get_to(vector.x);
            j.at(1).get_to(vector.y);
        }
    };

    template<>

    struct adl_serializer<Kotoba::Color>{

        static void to_json(json& j, const Kotoba::Color& color){

            j = json::array({color.r, color.g, color.b, color.a});
        }

        static void from_json(const json& j, Kotoba::Color& color){

            j.at(0).get_to(color.r);
            j.at(1).get_to(color.g);
            j.at(2).get_to(color.b);
            j.at(3).get_to(color.a);
        }
    };

    template<>
    struct adl_serializer<Kotoba::ColorComponent>{

        static void to_json(json& j, const Kotoba::ColorComponent& component){

            j = json{{"data", component.data}};
        }

        static void from_json(const json& j, Kotoba::ColorComponent& component){

            if (j.contains("data")) j.at("data").get_to(component.data);
        }
    };

    template<>

    struct adl_serializer<Kotoba::GeometryVariant>{

        static void to_json(json& j, const Kotoba::GeometryVariant& variant){

            std::visit([&j](const auto& shape){

                using T = std::decay_t<decltype(shape)>;

                if constexpr(std::is_same_v<T, Kotoba::Point>){

                    j = json{
                        {"type", "Point"},
                        {"position", shape.position}};

                }else if constexpr(std::is_same_v<T, Kotoba::Line>){

                    j = json{
                        {"type", "Line"},
                        {"start", shape.start},
                        {"end", shape.end},
                        {"thickness", shape.thickness}};

                }else if constexpr(std::is_same_v<T, Kotoba::Triangle>){

                    j = json{
                        {"type", "Triangle"},
                        {"a", shape.a},
                        {"b", shape.b},
                        {"c", shape.c}};

                }else if constexpr(std::is_same_v<T, Kotoba::Circle>){

                    j = json{
                        {"type", "Circle"},
                        {"radius", shape.radius}};

                }else if constexpr(std::is_same_v<T, Kotoba::Rectangle>){

                    j = json{
                        {"type", "Rectangle"},
                        {"dimensions", shape.dimensions}};

                }else if constexpr(std::is_same_v<T, Kotoba::Ellipse>){

                    j = json{
                        {"type", "Ellipse"},
                        {"radiusH", shape.radiusH},
                        {"radiusV", shape.radiusV}};

                }else if constexpr(std::is_same_v<T, Kotoba::Polygon>){

                    j = json{
                        {"type", "Polygon"},
                        {"sides", shape.sides},
                        {"radius", shape.radius},
                        {"rotation", shape.rotation}};
                }

            }, variant);
        }

        static void from_json(const json& j, Kotoba::GeometryVariant& variant){

            const std::string type = j.at("type").get<std::string>();

            if(type == "Point"){

                Kotoba::Point shape{};

                if (j.contains("position")) j.at("position").get_to(shape.position);

                variant = shape;

            }else if (type == "Line"){

                Kotoba::Line shape{};

                if(j.contains("start")) j.at("start").get_to(shape.start);

                if(j.contains("end"))
                    j.at("end").get_to(shape.end);

                if(j.contains("thickness")) j.at("thickness").get_to(shape.thickness);

                variant = shape;

            }else if (type == "Triangle"){

                Kotoba::Triangle shape{};

                if(j.contains("a")) j.at("a").get_to(shape.a);
                if(j.contains("b")) j.at("b").get_to(shape.b);
                if(j.contains("c")) j.at("c").get_to(shape.c);

                variant = shape;

            }else if (type == "Circle"){

                Kotoba::Circle shape{};

                if(j.contains("radius")) j.at("radius").get_to(shape.radius);

                variant = shape;

            }else if (type == "Rectangle"){

                Kotoba::Rectangle shape{};

                if(j.contains("dimensions")) j.at("dimensions").get_to(shape.dimensions);

                variant = shape;

            }else if (type == "Ellipse"){

                Kotoba::Ellipse shape{};

                if(j.contains("radiusH")) j.at("radiusH").get_to(shape.radiusH);

                if(j.contains("radiusV")) j.at("radiusV").get_to(shape.radiusV);

                variant = shape;

            }else if (type == "Polygon"){

                Kotoba::Polygon shape{};

                if(j.contains("sides")) j.at("sides").get_to(shape.sides);

                if(j.contains("radius")) j.at("radius").get_to(shape.radius);

                if(j.contains("rotation")) j.at("rotation").get_to(shape.rotation);

                variant = shape;

            }else{

                throw json::type_error::create(302, "Unknown GeometryVariant type: " + type, &j);
            }
        }
    };

    template<>

    struct adl_serializer<Kotoba::GeometryComponent>{

        static void to_json(json& j, const Kotoba::GeometryComponent& component){

            j = json{{"data", component.data}};
        }

        static void from_json(const json& j, Kotoba::GeometryComponent& component){

            if (j.contains("data")) j.at("data").get_to(component.data);
        }
    };

    template<>

    struct adl_serializer<Kotoba::TextureComponent>{

        static void to_json(json& j, const Kotoba::TextureComponent& component){

            j = json{{"resourceID", component.resourceID}};
        }

        static void from_json(const json& j, Kotoba::TextureComponent& component){

            if (j.contains("resourceID")) j.at("resourceID").get_to(component.resourceID);
        }
    };

    template<>

    struct adl_serializer<Kotoba::TextComponent>{

        static void to_json(json& j, const Kotoba::TextComponent& textComponent){

            j = json{
                {"text", textComponent.text},
                {"fontSize", textComponent.fontSize},
                {"spacing", textComponent.spacing},
                {"resourceID", textComponent.resourceID},
                {"color", textComponent.color}
            };
        }

        static void from_json(const json& j, Kotoba::TextComponent& textComponent){

            if (j.contains("text")) j.at("text").get_to(textComponent.text);
            if (j.contains("fontSize")) j.at("fontSize").get_to(textComponent.fontSize);
            if (j.contains("spacing")) j.at("spacing").get_to(textComponent.spacing);
            if (j.contains("resourceID")) j.at("resourceID").get_to(textComponent.resourceID);
            if (j.contains("color")) j.at("color").get_to(textComponent.color);
        }
    };

    template<>

    struct adl_serializer<Kotoba::RenderStyleComponent::RenderStyle>{

        using RenderStyle = Kotoba::RenderStyleComponent::RenderStyle;

        static void to_json(json& j, const RenderStyle& style){

            j = (style == RenderStyle::Outline) ? "Outline" : "Fill";
        }

        static void from_json(const json& j, RenderStyle& style){

            if (j.is_string()){

                const auto val = j.get<std::string>();

                style = (val == "Outline") ? RenderStyle::Outline : RenderStyle::Fill;

            }else if (j.is_number_integer()){

                style = static_cast<RenderStyle>(j.get<int>());
            }
        }
    };

    template<>

    struct adl_serializer<Kotoba::RenderStyleComponent>{

        static void to_json(json& j, const Kotoba::RenderStyleComponent& component){

            j = json{
                {"style", component.style},
                {"color", component.color}
            };
        }
        
        static void from_json(const json& j, Kotoba::RenderStyleComponent& component){

            if (j.contains("style")) j.at("style").get_to(component.style);
            if (j.contains("color")) j.at("color").get_to(component.color);
        }
    };

    template<>

    struct adl_serializer<Kotoba::LayerComponent>{

        static void to_json(json& j, const Kotoba::LayerComponent& component){

            j = json{{"layer", component.layer}};
        }

        static void from_json(const json& j, Kotoba::LayerComponent& component){
            
            if (j.contains("layer")) j.at("layer").get_to(component.layer);
        }
    };
}