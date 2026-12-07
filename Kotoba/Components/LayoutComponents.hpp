#pragma once
#include "Kotoba/Systems/Presentation/Layout/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Math/Vec.hpp"
#include <vector>
#include <nlohmann/json.hpp>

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

namespace nlohmann{

    template<>

    struct adl_serializer<Kotoba::Anchor>{

        using Anchor = Kotoba::Anchor;

        static void to_json(json& j, const Anchor& anchor){

            switch (anchor){

                case Anchor::TopLeft: j = "TopLeft"; break;
                case Anchor::TopCenter: j = "TopCenter"; break;
                case Anchor::TopRight: j = "TopRight"; break;
                case Anchor::CenterLeft: j = "CenterLeft"; break;
                case Anchor::Center: j = "Center"; break;
                case Anchor::CenterRight: j = "CenterRight"; break;
                case Anchor::BottomLeft: j = "BottomLeft"; break;
                case Anchor::BottomCenter: j = "BottomCenter"; break;
                case Anchor::BottomRight: j = "BottomRight"; break;
                default: j = "TopLeft"; break;
            }
        }

        static void from_json(const json& j, Anchor& anchor){

            if (j.is_string()){

                const auto val = j.get<std::string>();

                if(val == "TopCenter") anchor = Anchor::TopCenter;
                else if(val == "TopRight") anchor = Anchor::TopRight;
                else if(val == "CenterLeft") anchor = Anchor::CenterLeft;
                else if(val == "Center") anchor = Anchor::Center;
                else if(val == "CenterRight") anchor = Anchor::CenterRight;
                else if(val == "BottomLeft") anchor = Anchor::BottomLeft;
                else if(val == "BottomCenter") anchor = Anchor::BottomCenter;
                else if(val == "BottomRight") anchor = Anchor::BottomRight;
                else anchor = Anchor::TopLeft;

            } else if (j.is_number_integer()){

                anchor = static_cast<Anchor>(j.get<int>());
            }
        }
    };
 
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

    struct adl_serializer<Kotoba::LayoutComponent>{

        static void to_json(json& j, const Kotoba::LayoutComponent& component){

            j = json{
                {"anchor", component.anchor},
                {"offset", component.offset}
            };
        }

        static void from_json(const json& j, Kotoba::LayoutComponent& component){

            if (j.contains("anchor")) j.at("anchor").get_to(component.anchor);

            if (j.contains("offset")) j.at("offset").get_to(component.offset);
        }
    };

    template<>
    
    struct adl_serializer<Kotoba::Scene::Entity>{

            static void to_json(json& j, const Kotoba::Scene::Entity& entity){

                j = json{
                    {"index", entity.index},
                    {"generation", entity.generation}
                };
            }

            static void from_json(const json& j, Kotoba::Scene::Entity& entity){

                if (j.contains("index"))      j.at("index").get_to(entity.index);

                if (j.contains("generation")) j.at("generation").get_to(entity.generation);
            }
        };
        
    template<>
    
    struct adl_serializer<Kotoba::VerticalLayoutComponent>{

        static void to_json(json& j, const Kotoba::VerticalLayoutComponent& component){

            j = json{
                {"children", component.children},
                {"spacing", component.spacing}
            };
        }

        static void from_json(const json& j, Kotoba::VerticalLayoutComponent& component){

            if (j.contains("children")) j.at("children").get_to(component.children);

            if (j.contains("spacing"))  j.at("spacing").get_to(component.spacing);
        }
    };

    template<>

    struct adl_serializer<Kotoba::HorizontalLayoutComponent>{

        static void to_json(json& j, const Kotoba::HorizontalLayoutComponent& component){

            j = json{
                {"children", component.children},
                {"spacing", component.spacing}
            };
        }

        static void from_json(const json& j, Kotoba::HorizontalLayoutComponent& component){

            if (j.contains("children")) j.at("children").get_to(component.children);

            if (j.contains("spacing"))  j.at("spacing").get_to(component.spacing);
        }
    };

    template<>

    struct adl_serializer<Kotoba::GridLayoutComponent>{
        
        static void to_json(json& j, const Kotoba::GridLayoutComponent& component){

            j = json{
                {"children", component.children},
                {"elementsPerRow", component.elementsPerRow},
                {"spacingX", component.spacingX},
                {"spacingY", component.spacingY}
            };
        }

        static void from_json(const json& j, Kotoba::GridLayoutComponent& component){

            if (j.contains("children")) j.at("children").get_to(component.children);

            if (j.contains("elementsPerRow")) j.at("elementsPerRow").get_to(component.elementsPerRow);

            if (j.contains("spacingX")) j.at("spacingX").get_to(component.spacingX);

            if (j.contains("spacingY")) j.at("spacingY").get_to(component.spacingY);
        }
    };

}