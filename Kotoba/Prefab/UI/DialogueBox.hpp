#pragma once

#include "Kotoba/Components/GraphicalComponents.hpp"
#include "Kotoba/Components/InputComponents.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
namespace Kotoba{

    class DialogueBox{

        public:

        TransformComponent transform{Vec2f{64.0, 420.0}, Vec2f{1.0, 1.0}, 0.0};
        GeometryComponent boxGeometry{Rectangle{{672, 140}}};
        ColorComponent boxColor{Color{20, 24, 36, 225}};
        LayerComponent layer{10};
        PointerTargetComponent pointerTarget{};
        PointerModifierComponent pointerStyle{InputDevice::Mouse::MousePointerStyle::PointingHand};
        DialogueComponent dialogue{
            .lines = {},
            .currentLine = 0,
            .active = true,
            .finished = false
        };

        bool spawnTextEntity{true};
        Vec2f textOffset{24.0f, 20.0f};
        f32 fontSize{22.0f};
        f32 spacing{1.0f};
        ResourceID fontID{0};
        Color textColor{255, 255, 255, 255};

        bool attachInput{true};

        InputComponent input{

            .watchedSignals = {
                InputDevice::Keyboard::Button::Space,
                InputDevice::Keyboard::Button::Enter,
                InputDevice::Mouse::Button::Left
            }
        };

        DialogueBox() = default;

        DialogueBox(ResourceID font, std::vector<std::string> lines, Vec2f pos = {64.0f, 420.0f}, Vec2i boxSize = {672, 140})
            : 
            transform(pos, {1.0f, 1.0f}, 0.0f),
            boxGeometry(Rectangle{boxSize}),
            fontID(font){

            dialogue.lines = std::move(lines);
            dialogue.currentLine = 0;
            dialogue.active = !dialogue.lines.empty();
            dialogue.finished = dialogue.lines.empty();
        }

        Scene::Entity spawn(Scene& scene){

            self = scene.create();

            scene.add<TransformComponent>(self, transform);
            scene.add<GeometryComponent>(self, boxGeometry);
            scene.add<ColorComponent>(self, boxColor);
            scene.add<LayerComponent>(self, layer);
            scene.add<DialogueComponent>(self, dialogue);

            scene.add<PointerTargetComponent>(self, pointerTarget);
            scene.add<PointerModifierComponent>(self, pointerStyle);
            
            if(attachInput) scene.add<InputComponent>(self, input);
            
            if(spawnTextEntity){
                
                textEnt = scene.create();
                std::string initialLine = dialogue.lines.empty() ? "" : dialogue.lines[dialogue.currentLine];

                scene.add<TransformComponent>(textEnt,TransformComponent{
                        Vec2f{transform.position.x + textOffset.x, transform.position.y + textOffset.y},
                        transform.scale,
                        transform.rotation
                    });

                scene.add<TextComponent>(textEnt, TextComponent{initialLine, fontSize, spacing, fontID, textColor});

                scene.add<LayerComponent>(textEnt, LayerComponent{layer.layer + 1});
            }

            return self;
        }

        template <ComponentType T>

        T* getComponent(){

            if(!scene || !scene->valid(self)) return nullptr;
            
            return scene->get<T>(self);
        }

        Scene::Entity entity() const noexcept{

            return self; 
        }
        Scene::Entity textEntity() const noexcept{

            return textEnt; 
        }
        operator Scene::Entity() const noexcept{

            return self; 
        }

        private:

        Scene* scene{nullptr};
        Scene::Entity self{};
        Scene::Entity textEnt{};
    };

}