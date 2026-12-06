#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Input/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include <functional>
#include <string>

namespace Kotoba{

    class Button{

        public:

        TransformComponent transform{{0.0f, 0.0f}, {1.0f, 1.0f}, 0.0f};
        GeometryComponent geometry{Rectangle{{160, 44}}};
        ColorComponent color{{60, 120, 220, 255}};
        PointerTargetComponent pointerTarget{};
        PointerModifierComponent pointerStyle{InputDevice::Mouse::MousePointerStyle::PointingHand};

        bool hasTexture{false};
        ResourceID texture{};

        bool hasText{false};
        ResourceID font{};
        std::string label{"Button"};
        f32 fontSize{20.0f};
        f32 spacing{1};
        f32 zOrder{0};
        InputComponent input{

            .watchedSignals = {

                InputDevice::Mouse::Button::Left
            }
        };

        Button() = default;

        Button(ResourceID fontHandle, std::string buttonLabel, Vec2f pos = {0.0f, 0.0f}, Vec2i size = {160, 44}, Color bgColor = {60, 120, 220, 255}, i32 priority = 1)
            : 
            transform(pos, {1.0f, 1.0f}, 0.0f),
            geometry(Rectangle{size}),
            color(bgColor),
            hasText(true),
            font(fontHandle),
            label(std::move(buttonLabel)),
            pointerTarget(priority)
            {}

        Button(ResourceID tex, Vec2f pos = {0.0f, 0.0f}, Vec2i size = {160, 44}, Color tint = {255, 255, 255, 255}, i32 priority = 1)
            : 
            transform(pos, {1.0f, 1.0f}, 0.0f),
            geometry(Rectangle{size}),
            color(tint),
            hasTexture(true),
            texture(tex),
            pointerTarget(priority)            
            {}

        Scene::Entity spawn(Scene& scene){

            targetScene = &scene;

            self = scene.create();

            scene.add<TransformComponent>(self, transform);
            scene.add<GeometryComponent>(self, geometry);
            scene.add<ColorComponent>(self, color);
            scene.add<InputComponent>(self, input);
            scene.add<PointerTargetComponent>(self, pointerTarget);
            scene.add<PointerModifierComponent>(self, pointerStyle);
            scene.add<LayerComponent>(self, zOrder);
            if(hasTexture) scene.add<TextureComponent>(self, texture);
            

            if(hasText) scene.add<TextComponent>(self, TextComponent{label, fontSize, spacing, font});
            
            return self;
        }

        template<ComponentType T>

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