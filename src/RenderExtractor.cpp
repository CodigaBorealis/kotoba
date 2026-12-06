#include "Kotoba/Systems/Presentation/Renderer/RenderExtractor.hpp"
#include "Kotoba/Components/TransformationComponents.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/ResourceLoader.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Components/GraphicalComponents.hpp"
#include <variant>
#include <vector>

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

        result.reserve(previousBatchSize);

        bool hasLayers{false};  
        
        scene->forEachEntity([&](Scene::Entity entity) {

            DrawCommand base{};

            if(auto* transform = scene->get<TransformComponent>(entity)){

                base.position = transform->position;
                base.scale = transform->scale;
                base.rotation = transform->rotation;
                base.origin = transform->origin;
            }

            if(auto* color = scene->get<ColorComponent>(entity)){

                base.tint = color->data;
            }

            if(auto* renderStyle = scene->get<RenderStyleComponent>(entity)){
            

                base.outlineOnly = renderStyle->style == RenderStyleComponent::RenderStyle::Outline;
                base.outlineColor = renderStyle->color;
                
            }

            Vec2f geometrySize{0.0f, 0.0f};
            bool hasRectSize{false};

            if(auto* geometry = scene->get<GeometryComponent>(entity)){
                
                DrawCommand command = base;

                command.drawable = std::visit([](const auto& shape) -> Drawable{

                    return shape;

                },geometry->data);
                
                //Used to override the resulting size of a texture when rendering it inside a rectangle
                //Drawing textures inside a shape is only supported for rectangles
                if(auto* rect  = std::get_if<Rectangle>(&command.drawable)){

                    command.size.x = rect->dimensions.x;
                    command.size.y = rect->dimensions.y;

                    geometrySize = command.size;
                    hasRectSize = true;
                }
                
                if(auto* layer = scene->get<LayerComponent>(entity)){
                    
                    hasLayers = true;
                    command.zOrder = layer->layer;
                }

                result.push_back(std::move(command));
            }

            if(auto* texture = scene->get<TextureComponent>(entity)){

                DrawCommand command = base;

                auto tex = resources.getTexture(texture->resourceID);

                command.drawable = tex;

                if(hasRectSize){

                    command.size = geometrySize;
                    
                }else if(command.size.x == 0 && command.size.y == 0){

                    command.size.x = tex->width();
                    command.size.y = tex->height();
                }

                if(auto* layer = scene->get<LayerComponent>(entity)){
                    
                    hasLayers = true;
                    command.zOrder = layer->layer;
                }

                result.push_back(std::move(command));

            }

            if(auto* text = scene->get<TextComponent>(entity)){

                DrawCommand command = base;

                command.tint = text->color;
                
                command.drawable = TextCommand{
                    text->text,
                    resources.getFont(text->resourceID),
                    text->fontSize,
                    text->spacing
                };

                if(auto* layer = scene->get<LayerComponent>(entity)){
                    
                    hasLayers = true;
                    command.zOrder = layer->layer;
                
                }

                result.push_back(std::move(command));
            }
            
        });

        previousBatchSize = result.size();
        
        if(hasLayers) std::stable_sort(result.begin(), result.end(), [](const DrawCommand& a, const DrawCommand& b){return a.zOrder < b.zOrder;});

        return result;
    }

}