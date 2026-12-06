#include "Kotoba/Systems/Presentation/Renderer/Camera.hpp"
#include <raylib.h>

namespace Kotoba{

    namespace{
        
        ::Camera2D toRaylib(Vec2f offset, Vec2f target, f32 rotation, f32 zoom) noexcept{

                return ::Camera2D{.offset = ::Vector2{offset.x, offset.y},.target = ::Vector2{target.x, target.y},.rotation = rotation,.zoom = (zoom > 1e-4f) ? zoom : 1e-4f
            };
        }
    }

    Vec2f Camera::virtualToWorld(Vec2f virtualPos) const noexcept{

        const ::Vector2 world = ::GetScreenToWorld2D(::Vector2{virtualPos.x, virtualPos.y}, toRaylib(offset, target, rotation, zoom));

        return Vec2f{world.x, world.y};
    }

    Vec2f Camera::worldToVirtual(Vec2f worldPos) const noexcept{

        const ::Vector2 virt = ::GetWorldToScreen2D(::Vector2{worldPos.x, worldPos.y}, toRaylib(offset, target, rotation, zoom));
        
        return Vec2f{virt.x, virt.y};
    }

};