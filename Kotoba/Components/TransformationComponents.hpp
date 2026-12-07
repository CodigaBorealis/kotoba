#pragma once
#include "Kotoba/Math/Vec.hpp"
#include <nlohmann/json.hpp>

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

namespace nlohmann {

    template<>
    struct adl_serializer<Kotoba::Vec2f> {
        static void to_json(json& j, const Kotoba::Vec2f& v) {
            j = json::array({v.x, v.y});
        }

        static void from_json(const json& j, Kotoba::Vec2f& v) {
            j.at(0).get_to(v.x);
            j.at(1).get_to(v.y);
        }
    };

    template<>

    struct adl_serializer<Kotoba::TransformComponent>{

        static void to_json(json& j, const Kotoba::TransformComponent& component){

            j = json{
                {"position", component.position},
                {"scale", component.scale},
                {"origin", component.origin},
                {"rotation", component.rotation}
            };
        }

        static void from_json(const json& j, Kotoba::TransformComponent& component){

            if (j.contains("position")) j.at("position").get_to(component.position);

            if (j.contains("scale"))    j.at("scale").get_to(component.scale);

            if (j.contains("origin"))   j.at("origin").get_to(component.origin);

            if (j.contains("rotation")) j.at("rotation").get_to(component.rotation);
        }
    };

}