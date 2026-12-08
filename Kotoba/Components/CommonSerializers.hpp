#pragma once
#include "Kotoba/Math/Vec.hpp"
#include <nlohmann/json.hpp>

namespace nlohmann{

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

}