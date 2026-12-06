#include "Kotoba/Systems/Presentation/Renderer/WindowRenderer.hpp"
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Math/Constants.hpp"
#include "Kotoba/Math/Rect.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Camera.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"
#include "Kotoba/Systems/Window/Window.hpp"
#include "Kotoba/Core/Raylib.hpp"
#include "Kotoba/Core/Resources.hpp"
#include "Kotoba/Systems/Presentation//Renderer/Transform.hpp"
#include <iterator>
#include <raylib.h>
#include <utility>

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
        Color clearColor{20, 20, 20, 255};
        Vec2i baseResolution{1920, 1080};
        Vec2f renderTargetOffset{0, 0};
        f32 scale{1.0f};
        Camera activeCamera{.target = {0, 0}, .offset = {0, 0}, .rotation = 0, .zoom = 1};
        bool useCamera{true};

    };
    namespace{
        
        /**
        - Draws a point command at its position with the command tint color.
        - @param cmd Point geometry specification.
        - @param data DrawCommand containing position and tint color.
        */
        void drawCommand(const Point& cmd, const DrawCommand& data){


            RendererUtils::drawWithTransform(data, [&](){

                    ::DrawPixel(static_cast<int>(cmd.position.x), static_cast<int>(cmd.position.y), data.tint);
                });        
        }
        /**
        - Draws a thick line segment using the command tint color.
        - @param cmd Line segment geometry and thickness.
        - @param data DrawCommand containing tint color.
        */
        void drawCommand(const Line& cmd, const DrawCommand& data){

            RendererUtils::drawWithTransform(data, [&](){

                ::DrawLineEx(cmd.start, cmd.end, cmd.thickness,data.tint);
            });
        }
        /**
        - Draws a filled or outlined circle at the command's position.
        - @param cmd Circle geometry specification.
        - @param data DrawCommand containing position, outline flag, and tint.
        */
        void drawCommand(const Circle& cmd, const DrawCommand& data){

            RendererUtils::drawWithTransform(data, [&](){

                if(data.outlineOnly){

                    ::DrawCircleLines(0, 0, cmd.radius, data.tint);

                }else{

                    ::DrawCircle(0, 0, cmd.radius, data.tint);
                }
            });
        }
        /**
        - Draws a filled or outlined triangle using the command tint color.
        - @param cmd Triangle vertex geometry.
        - @param data DrawCommand containing outline flag and tint color.
        */
        void drawCommand(const Triangle& cmd, const DrawCommand& data){

            RendererUtils::drawWithTransform(data, [&](){

                if(data.outlineOnly){

                    ::DrawTriangleLines(cmd.a, cmd.b, cmd.c, data.tint);

                }else{

                    ::DrawTriangle(cmd.a, cmd.b, cmd.c, data.tint);

                }
            });
        }
        /**
        - Draws a filled or outlined rectangle transformed by position,
        - dimensions, origin, rotation, and tint.
        - @param cmd Rectangle dimension specification.
        - @param data DrawCommand containing transform and style data.
        */
        void drawCommand(const Rectangle& cmd, const DrawCommand& data){

            const f32 w = static_cast<f32>(cmd.dimensions.x) * data.scale.x;
            const f32 h = static_cast<f32>(cmd.dimensions.y) * data.scale.y;

            if(data.outlineOnly){

                RendererUtils::drawWithTransform(data, [&](){

                    ::DrawRectangleLinesEx({0.0f, 0.0f, static_cast<f32>(cmd.dimensions.x), static_cast<f32>(cmd.dimensions.y)}, 1.0f, data.tint);
                });

            }else{

                ::DrawRectanglePro({data.position.x, data.position.y, w, h}, {data.origin.x * data.scale.x, data.origin.y * data.scale.y}, data.rotation, data.tint);
            }
        }
        /**
        - Draws a filled or outlined ellipse at the command's position.
        - @param cmd Ellipse horizontal and vertical radii.
        - @param data DrawCommand containing position, outline flag, and tint.
        */
        void drawCommand(const Ellipse& cmd, const DrawCommand& data){

            RendererUtils::drawWithTransform(data, [&](){

                if(data.outlineOnly){

                    ::DrawEllipseLines(0, 0, cmd.radiusH, cmd.radiusV, data.tint);

                }else{

                    ::DrawEllipse(0, 0, cmd.radiusH, cmd.radiusV, data.tint);
                }
            });
        }
        /**
        - Draws a filled or outlined regular polygon at the command's
        - position.
        - @param cmd Polygon side count and radius.
        - @param data DrawCommand containing position, rotation, outline flag,
        - and tint.
        */
        void drawCommand(const Polygon& cmd, const DrawCommand& data){

            RendererUtils::drawWithTransform(data, [&](){

                if(data.outlineOnly){

                    ::DrawPolyLines({0.0f, 0.0f}, cmd.sides, cmd.radius, cmd.rotation, data.tint);

                }else{
                
                    ::DrawPoly({0.0f, 0.0f}, cmd.sides, cmd.radius, cmd.rotation, data.tint);
                }
            });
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

            ::Rectangle source{0.0f, 0.0f, static_cast<f32>(cmd->width()), static_cast<f32>(cmd->height())};
            ::Rectangle destination{data.position.x, data.position.y, data.size.x * data.scale.x, data.size.y * data.scale.y};
            
            Vec2f scaledOrigin{data.origin.x * data.scale.x, data.origin.y * data.scale.y};

            ::DrawTexturePro(cmd->native(), source, destination, scaledOrigin, data.rotation, data.tint);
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

            ::DrawTextPro(cmd.font->native(), cmd.text.c_str(), data.position, {data.origin.x * data.scale.x, data.origin.y * data.scale.y}, data.rotation, cmd.fontSize * data.scale.y, cmd.spacing * data.scale.x, data.tint);
        }

        std::pair<Vec2f, f32> computeViewportTransform(Window& window, Vec2i baseResolution){

                Vec2u winSize = window.getSize();

                if(winSize.x == 0 || winSize.y == 0 || baseResolution.x <= 0 || baseResolution.y <= 0) return {};
                
                f32 baseW = static_cast<f32>(baseResolution.x);
                f32 baseH = static_cast<f32>(baseResolution.y);
                f32 winW = static_cast<f32>(winSize.x);
                f32 winH = static_cast<f32>(winSize.y);

                f32 scale = std::min(winW / baseW, winH / baseH);
                f32 scaledW = baseW * scale;
                f32 scaledH = baseH * scale;

                Vec2f offset{(winW - scaledW) * 0.5f,(winH - scaledH) * 0.5f};

                return {offset, scale};
        }

        ::Camera2D toRaylib(Vec2f offset, Vec2f target, f32 rotation, f32 zoom) noexcept{

                return ::Camera2D{.offset = ::Vector2{offset.x, offset.y},.target = ::Vector2{target.x, target.y},.rotation = rotation,.zoom = (zoom > 1e-4f) ? zoom : 1e-4f
            };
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

    Renderer::~Renderer(){

        if(impl->canvas.id != 0) ::UnloadRenderTexture(impl->canvas);
    }

    Renderer::Renderer(Window& window, const RenderConfig& config)
        :
        impl(std::make_unique<Impl>(window))
        {
            Vec2u size = window.getSize();
            impl->baseResolution = config.baseResolution;
            impl->canvas = ::LoadRenderTexture(config.baseResolution.x, config.baseResolution.y);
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

        if(impl->useCamera) ::BeginMode2D(toRaylib(impl->activeCamera.offset, impl->activeCamera.target, impl->activeCamera.rotation, impl->activeCamera.zoom));
    }

    /**
    - Ends offscreen canvas rendering and presents the flipped, scaled
    - canvas to the screen.
    */
    void Renderer::endFrame(){

        if(impl->useCamera) ::EndMode2D();

        auto viewPort = computeViewportTransform(impl->window, impl->baseResolution);

        impl->renderTargetOffset = viewPort.first;

        impl->scale = viewPort.second;

        ::EndTextureMode();

        ::BeginDrawing();
            
        ::ClearBackground(impl->clearColor);

        RectF source{0.0f, 0.0f, static_cast<f32>(impl->baseResolution.x), static_cast<f32>(-impl->baseResolution.y)};//Canvas is flipped otherwise

        RectF dest{impl->renderTargetOffset.x, impl->renderTargetOffset.y, impl->baseResolution.x * impl->scale, impl->baseResolution.y * impl->scale
        };

        ::DrawTexturePro(impl->canvas.texture, source, dest, {0, 0}, 0.0f, {255, 255, 255, 255});

        ::EndDrawing();
        
    }

    Vec2i Renderer::virtualResolution() const{

        return impl->baseResolution;
    }

    Vec2f Renderer::renderOffset() const{

        return impl->renderTargetOffset;
    }

    f32 Renderer::scale() const{

        return impl->scale;
    }

    void Renderer::setCamera(const Camera &camera){

        impl->activeCamera = camera;
    }

    const Camera& Renderer::camera() const noexcept{

        return impl->activeCamera;
    }

    void Renderer::enableCamera(bool enabled) noexcept{

        impl->useCamera = enabled;
    }
}