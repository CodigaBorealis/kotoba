#pragma once
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Systems/Presentation/Renderer/RenderExtractor.hpp"
#include "Kotoba/Systems/Window/Window.hpp"
#include "Kotoba/Systems/Presentation/Renderer/WindowRenderer.hpp"

namespace Kotoba{

    class PresentationSubsystem{

        public:

        explicit PresentationSubsystem(Window& window, ResourceManager& resources, const RenderConfig& config)
            :
            rndr(window, config),
            extrctor(resources)
            {}

        void presentScene(Scene* scene);

        Renderer& renderer(){

            return rndr;
        }

        private:

        Renderer rndr;
        RenderExtractor extrctor;

    };
}