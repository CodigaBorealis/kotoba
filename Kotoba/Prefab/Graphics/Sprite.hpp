#pragma once
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp" 
#include <utility>

namespace Kotoba{

    class Sprite{

        public:

        TransformComponent transform{{0.0f, 0.0f}, {1.0f, 1.0f}, 0.0f};
        GeometryComponent geometry{Rectangle{{64, 64}}};
        i32 zOrder{0};
        ColorComponent color{{255,255,255,255}};
        bool hasTexture{false};
        ResourceID texture{};

        Sprite() = default;

        explicit constexpr Sprite(ResourceID texture, Vec2f position = {0.0f, 0.0f}, Vec2i size = {64, 64}, Color tint = {255, 255, 255, 255})
            :
            transform(position, {1.0f, 1.0f}, 0.0f),
            geometry(Rectangle{size}),
            color(tint),
            hasTexture(true),
            texture(texture)
            {}

        Scene::Entity spawn(Scene& scene){

            targetScene = &scene;

            self = targetScene->create();

            targetScene->add<TransformComponent>(self, transform);
            targetScene->add<GeometryComponent>(self, geometry);
            targetScene->add<ColorComponent>(self, color);
            scene.add<LayerComponent>(self, zOrder);

            if(hasTexture) targetScene->add<TextureComponent>(self, texture);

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