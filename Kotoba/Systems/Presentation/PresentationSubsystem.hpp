#pragma once
#include "Kotoba/Systems/Presentation/Renderer/RenderExtractor.hpp"
#include "Kotoba/Systems/Window/Window.hpp"
#include "Kotoba/Systems/Presentation/Renderer/WindowRenderer.hpp"

namespace Kotoba{

    class PresentationSubsystem{

        public:

        explicit PresentationSubsystem(Window& window, ResourceManager& resources)
            :
            rndr(window),
            extrctor(resources)
            {}

        void presentScene(Scene& scene);

        Renderer& renderer(){

            return rndr;
        }

        private:

        Renderer rndr;
        RenderExtractor extrctor;

    };
}