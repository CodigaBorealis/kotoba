#include "Kotoba/Systems/Presentation/Renderer/RenderExtractor.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/ResourceLoader.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include <variant>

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
                
                //Used to override the resulting size of a texture when rendering it inside a rectangle
                //Drawing textures inside a shape is only supported for rectangles
                if(auto* rect  = std::get_if<Rectangle>(&command.drawable)){

                    command.size.x = rect->dimensions.x;
                    command.size.y = rect->dimensions.y;
                }
            }

            if(auto* texture = scene->get<TextureComponent>(entity)){

                hasGraphics = true;

                auto tex = resources.getTexture(texture->resourceID);

                command.drawable = tex;

                if(command.size.x == 0 && command.size.y == 0){

                    command.size.x = tex->width();
                    command.size.y = tex->height();
                }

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