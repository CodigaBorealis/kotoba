#include "Kotoba/Systems/Presentation/Renderer/WindowRenderer.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Math/Rect.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"
#include "Kotoba/Systems/Window/Window.hpp"
#include "Kotoba/Core/Raylib.hpp"
#include "Kotoba/Core/Resources.hpp"
#include <iterator>

namespace Kotoba{

    struct Renderer::Impl{

        Impl(Window& window)
            :
            window(window),
            baseResolution(window.getSize())
            {}

        Window& window;
        ::RenderTexture2D canvas{};
        std::vector<DrawCommand> queuedCommands{};
        Color clearColor{0, 255, 0, 255};
        Vec2f baseResolution{1280, 720};
        Vec2f renderTargetOffset{0, 0};
        f32 scale{1.0f};

    };

    Renderer::~Renderer(){

        if(impl->canvas.id != 0) ::UnloadRenderTexture(impl->canvas);
    }

    Renderer::Renderer(Window& window)
        :
        impl(std::make_unique<Impl>(window))
        {
            Vec2u size = window.getSize();
            impl->baseResolution = {static_cast<f32>(size.x), static_cast<f32>(size.y)};
            impl->canvas = ::LoadRenderTexture(static_cast<i32>(size.x), static_cast<i32>(size.y));
        }
    /**
    - Enqueues a single draw command for rendering on the current frame.
    - @param command DrawCommand to append to the queue.
    */
    void Renderer::submit(DrawCommand command){

        impl->queuedCommands.push_back(std::move(command));
    }
    /**
    - Enqueues multiple draw commands for rendering on the current frame.
    - @param commands Vector of DrawCommand objects to move into the queue.
    */
    void Renderer::submitBatch(std::vector<DrawCommand> commands){

        impl->queuedCommands.reserve(impl->queuedCommands.size() + commands.size());

        std::move(commands.begin(), commands.end(), std::back_inserter(impl->queuedCommands));
    }
    /**
    - Begins rendering into the offscreen canvas and clears it with the
    - clear color.
    */
    void Renderer::beginFrame(){

        ::BeginTextureMode(impl->canvas);
        ::ClearBackground(impl->clearColor);
    }

    namespace{
        /**
        - Draws a point command at its position with the command tint color.
        - @param cmd Point geometry specification.
        - @param data DrawCommand containing position and tint color.
        */
        void drawCommand(const Point& cmd, const DrawCommand& data){


            ::DrawPixel(cmd.position.x, cmd.position.y, data.tint);
        }
        /**
        - Draws a thick line segment using the command tint color.
        - @param cmd Line segment geometry and thickness.
        - @param data DrawCommand containing tint color.
        */
        void drawCommand(const Line& cmd, const DrawCommand& data){

            ::DrawLineEx(cmd.start, cmd.end, cmd.thickness,data.tint);
        }
        /**
        - Draws a filled or outlined circle at the command's position.
        - @param cmd Circle geometry specification.
        - @param data DrawCommand containing position, outline flag, and tint.
        */
        void drawCommand(const Circle& cmd, const DrawCommand& data){

            if(data.outlineOnly){

                ::DrawCircleLines(data.position.x, data.position.y, cmd.radius, data.tint);

            }else{

                ::DrawCircle(data.position.x, data.position.y, cmd.radius, data.tint);
            }
        }
        /**
        - Draws a filled or outlined triangle using the command tint color.
        - @param cmd Triangle vertex geometry.
        - @param data DrawCommand containing outline flag and tint color.
        */
        void drawCommand(const Triangle& cmd, const DrawCommand& data){

            if(data.outlineOnly){

                ::DrawTriangleLines(cmd.a, cmd.b, cmd.c, data.tint);

            }else{

                ::DrawTriangle(cmd.a, cmd.b, cmd.c, data.tint);
            }
        }
        /**
        - Draws a filled or outlined rectangle transformed by position,
        - dimensions, origin, rotation, and tint.
        - @param cmd Rectangle dimension specification.
        - @param data DrawCommand containing transform and style data.
        */
        void drawCommand(const Rectangle& cmd, const DrawCommand& data){

            if(data.outlineOnly){

                ::DrawRectangleLines(data.position.x, data.position.y, cmd.dimensions.x, cmd.dimensions.y, data.tint);

            }else{

                ::DrawRectanglePro({data.position.x, data.position.y, static_cast<f32>(cmd.dimensions.x), static_cast<f32>(cmd.dimensions.y)}, data.origin, data.rotation, data.tint);
            }
        }
        /**
        - Draws a filled or outlined ellipse at the command's position.
        - @param cmd Ellipse horizontal and vertical radii.
        - @param data DrawCommand containing position, outline flag, and tint.
        */
        void drawCommand(const Ellipse& cmd, const DrawCommand& data){

            if(data.outlineOnly){

                ::DrawEllipseLines(data.position.x, data.position.y, cmd.radiusH, cmd.radiusV, data.tint);

            }else{

                ::DrawEllipse(data.position.x, data.position.y, cmd.radiusH, cmd.radiusV, data.tint);
            }
        }
        /**
        - Draws a filled or outlined regular polygon at the command's
        - position.
        - @param cmd Polygon side count and radius.
        - @param data DrawCommand containing position, rotation, outline flag,
        - and tint.
        */
        void drawCommand(const Polygon& cmd, const DrawCommand& data){

            if(data.outlineOnly){

                ::DrawPolyLines(data.position, cmd.sides, cmd.radius, data.rotation, data.tint);

            }else{

                ::DrawPoly(data.position, cmd.sides, cmd.radius, data.rotation, data.tint);
            }
        }
        /**
        - Draws a scaled and rotated Texture at the command's position and
        - origin.
        - @param cmd Shared pointer to the Texture to draw.
        - @param data DrawCommand containing transform and tint data.
        - @throws GraphicsException If cmd is null.
        */
        void drawCommand(std::shared_ptr<Texture> cmd, const DrawCommand& data){

            if(!cmd) throw GraphicsException("Renderer expected a Texture pointer, got nullptr", ErrorCode::NullPointerException);


            ::Rectangle source{0,0, static_cast<f32>(cmd->width()), static_cast<f32>(cmd->height())};
            
            ::Rectangle destination{data.position.x, data.position.y, data.size.x * data.scale.x, data.size.y * data.scale.y};

            ::DrawTexturePro(cmd->native(), source, destination, data.origin, data.rotation, data.tint);
        }
        /**
        - Draws a positioned, scaled, and rotated text string using the
        - specified font.
        - @param cmd TextCommand containing string, font, font size, and
        - spacing.
        - @param data DrawCommand containing position, origin, rotation, and
        - tint.
        - @throws GraphicsException If cmd.font is null.
        */
        void drawCommand(const TextCommand cmd, const DrawCommand& data){

            if(!cmd.font) throw GraphicsException("Renderer expected a Font pointer, got nullptr", ErrorCode::NullPointerException);

            ::DrawTextPro(cmd.font->native(), cmd.text.c_str(), data.position, data.origin, data.rotation, cmd.fontSize, cmd.spacing, data.tint);
        }
    }
    /**
    - Dispatches all queued draw commands to the active canvas and clears
    - the queue.
    */
    void Renderer::draw(){

        for(const auto& command : impl->queuedCommands){

            std::visit([&command](const auto& drawable){

                drawCommand(drawable, command);

            }, command.drawable);
        }

        impl->queuedCommands.clear();
    }
    /**
    - Ends offscreen canvas rendering and presents the flipped, scaled
    - canvas to the screen.
    */
    void Renderer::endFrame(){

        ::EndTextureMode();

        
        ::BeginDrawing();
            
        ::ClearBackground(impl->clearColor);

        RectF source{0.0f, 0.0f, impl->baseResolution.x, -impl->baseResolution.y};//Canvas is flipped otherwise

        RectF dest{impl->renderTargetOffset.x,
             impl->renderTargetOffset.y,
            impl->baseResolution.x * impl->scale,
            impl->baseResolution.y * impl->scale
        };

        ::DrawTexturePro(impl->canvas.texture, source, dest, {0, 0}, 0.0f, {255, 255, 255, 255});

        ::EndDrawing();

        }

        Vec2f Renderer::virtualResolution() const{

            return impl->baseResolution;
        }

        Vec2f Renderer::renderOffset() const{

            return impl->renderTargetOffset;
        }

        f32 Renderer::scale() const{

            return impl->scale;
        }


}