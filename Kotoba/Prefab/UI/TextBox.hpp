#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include <string>

namespace Kotoba{

    class Textbox{

        public:

        TransformComponent transform{{0.0f, 0.0f}, {1.0f, 1.0f}, 0.0f};
        GeometryComponent boxGeometry{Rectangle{{240, 40}}};
        ColorComponent boxColor{{255, 255, 255, 255}};
        ColorComponent textColor{{0, 0, 0, 255}};
        std::string text{""};
        f32 fontSize{20.0f};
        f32 spacing{1};
        i32 zOrder{0};
        bool hasFont{false};
        ResourceID font{};

        InputComponent input{

            .watchedSignals ={
                InputDevice::Mouse::Button::Left,
                InputDevice::Keyboard::Button::Space
            }
        };

        bool attachInput{true};

        Textbox() = default;

        Textbox(ResourceID font, Vec2f pos = {0.0f, 0.0f}, Vec2i boxSize = {240, 40}, std::string text = "text", f32 fontSize = 20.0f)
            : 
            transform{pos, {1.0f, 1.0f}, 0.0f},
            boxGeometry{Rectangle{boxSize}},
            text{std::move(text)},
            fontSize{fontSize},
            font{font},
            hasFont{true} 
            {}

        Scene::Entity spawn(Scene& scene){
            
            targetScene = &scene;
            self = scene.create();

            scene.add<TransformComponent>(self, transform);
            scene.add<GeometryComponent>(self, boxGeometry);
            scene.add<ColorComponent>(self, boxColor);
            scene.add<LayerComponent>(self, zOrder);

            if(hasFont) scene.add<TextComponent>(self, TextComponent{text, fontSize, spacing, font});
            

            if(attachInput) scene.add<InputComponent>(self, input);
            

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