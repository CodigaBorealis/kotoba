#pragma once
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp" 
#include <utility>

namespace Kotoba{

    class Label{
 
        public:
        
        TransformComponent transform{{0.0f, 0.0f}, {1.0f, 1.0f}, 0.0f};
        ColorComponent color{{0, 0, 0, 255}};
        std::string text{"Text"};
        f32 fontSize{24.0f};
        f32 spacing{1};
        bool hasFont{false};
        ResourceID font{}; 

        Label() = default;

        Label(ResourceID font, std::string text, Vec2f position = {0.0f, 0.0f}, float size = 24.0f, Color textColor = {0, 0, 0, 255})
            :
            transform(position, {1.0f, 1.0f}, 0.0f),
            color(textColor),
            text(std::move(text)),
            fontSize(size),
            font(font),
            hasFont(true)
            {}

        Scene::Entity spawn(Scene& scene){

            targetScene = &scene;
            self = scene.create();

            scene.add<TransformComponent>(self, transform);
            scene.add<ColorComponent>(self, color);

            if(hasFont) scene.add<TextComponent>(self, TextComponent{text, fontSize, spacing, font});
            
            return self;
        }

        template <ComponentType T>

        T* getComponent(){
            
            if(!targetScene || !targetScene->valid(self)) return nullptr;
            
            return targetScene->get<T>(self);
        }

        Scene::Entity entity() const noexcept{

             return self; 
        }

        operator Scene::Entity() const noexcept{

             return self; 
        }

        private:
        
        Scene* targetScene{nullptr};
        Scene::Entity self{};
    };
}