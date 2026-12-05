#pragma once
#include "Kotoba/Core/Raylib.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"

namespace Kotoba::RendererUtils{

    template <typename DrawFn>

    void drawWithTransform(const DrawCommand& data, DrawFn&& fn){

        ::rlPushMatrix();

        ::rlTranslatef(data.position.x, data.position.y, 0.0f);

        ::rlRotatef(data.rotation, 0.0f, 0.0f, 1.0f);

        ::rlScalef(data.scale.x, data.scale.y, 1.0f);

        ::rlTranslatef(-data.origin.x, -data.origin.y, 0.0f);

        fn();

        ::rlPopMatrix();
    }
}