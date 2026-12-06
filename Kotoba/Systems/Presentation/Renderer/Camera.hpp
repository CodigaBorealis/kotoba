#pragma once
#include "Kotoba/Math/Vec.hpp"

namespace Kotoba{

    struct Camera{

        Vec2f target{0, 0};
        Vec2f offset{0, 0};
        f32 rotation{0};
        f32 zoom{1};

        Vec2f virtualToWorld(Vec2f virtualPos) const noexcept;
        Vec2f worldToVirtual(Vec2f worldPos) const noexcept;
    };

}