#include "Kotoba/Systems/Presentation/Renderer/RenderExtractor.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/ResourceLoader.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"

namespace Kotoba{
    /**
    - Scans entities in a scene and builds draw commands from their
    - transform, color, geometry, texture, style, and text components.
    - @param scene Pointer to the Scene to inspect for graphical components.
    - @return Vector of DrawCommand objects collected from entities with at
    - least one graphical component.
    */
    std::vector<DrawCommand> RenderExtractor::collectDrawCommands(Scene* scene){
        
        std::vector<DrawCommand> result{};
        
        scene->forEachEntity([&](Scene::Entity entity) {

            bool hasGraphics{false};
            DrawCommand command{};

            if(auto* transform = scene->get<TransformComponent>(entity)){

                hasGraphics = true;
                command.position = transform->position;
                command.scale = transform->scale;
                command.rotation = transform->rotation;
                command.origin = transform->origin;
            }

            if(auto* color = scene->get<ColorComponent>(entity)){

                hasGraphics = true;
                command.tint = color->data;
            }

            if(auto* geometry = scene->get<GeometryComponent>(entity)){

                hasGraphics = true;
                
                command.drawable = std::visit([](const auto& shape) -> Drawable{

                    return shape;

                },geometry->data);
            }

            if(auto* texture = scene->get<TextureComponent>(entity)){

                hasGraphics = true;
                command.drawable = resources.getTexture(texture->resourceID);
            }

            if(auto* renderStyle = scene->get<RenderStyleComponent>(entity)){
            
                hasGraphics = true;


                command.outlineOnly = renderStyle->style == RenderStyleComponent::RenderStyle::Outline;
                command.outlineColor = renderStyle->color;
                
            }

            if(auto* text = scene->get<TextComponent>(entity)){

                hasGraphics = true;

                command.drawable = TextCommand{
                    text->text,
                    resources.getFont(text->resourceID),
                    text->fontSize,
                    text->spacing
                };
            }

            if(!hasGraphics) return;
            
            result.push_back(std::move(command));
        });

        return result;

    }

}