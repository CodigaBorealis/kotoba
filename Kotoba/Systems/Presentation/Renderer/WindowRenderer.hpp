#pragma once
#include <memory>
#include <vector>
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Types.hpp"

namespace Kotoba{

    struct Window;
    struct Camera;

    class Renderer{
        public:

        Renderer(Window& window, const RenderConfig& config);
        ~Renderer();

        void beginFrame();//Starts the drawing process
        void submit(DrawCommand command);//Queues a draw command, must be called before the frame starts or after it ends never in between
        void submitBatch(std::vector<DrawCommand> commands);//Submit a batch of draw commands, must be called before the frame starts or after it ends never in between
        void draw();//Draws all the queued commands, commands must be regenerated every frame
        void endFrame();//Finalizes the drawing process
        
        Vec2i virtualResolution() const;
        Vec2f renderOffset() const;
        f32 scale() const;

        void setCamera(const Camera& camera);
        const Camera& camera()  const noexcept;
        void enableCamera(bool enabled) noexcept;

        private:
        
        struct Impl;
        std::unique_ptr<Impl> impl;
    
    };

}