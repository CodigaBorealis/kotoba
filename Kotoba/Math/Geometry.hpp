#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Presentation/Renderer/Types.hpp"
#include "Vec.hpp"

 namespace Kotoba::Math{
 
    
        inline constexpr f32 kPointHitRadius = 4.0f;//click radius in pixels
    
        inline constexpr f32 cross2D(Vec2f u, Vec2f v){

            return u.x * v.y - u.y * v.x;
        }

        inline constexpr bool hitPoint(const Point& pt, Vec2f mouse){

            const f32 dx = mouse.x - static_cast<f32>(pt.position.x);

            const f32 dy = mouse.y - static_cast<f32>(pt.position.y);

            return (dx * dx + dy * dy) <= (kPointHitRadius * kPointHitRadius);
        }

        inline constexpr bool hitLine(const Line& line, Vec2f mouse){

            const f32 ax = static_cast<f32>(line.start.x);
            const f32 ay = static_cast<f32>(line.start.y);
            const f32 bx = static_cast<f32>(line.end.x);
            const f32 by = static_cast<f32>(line.end.y);

            const f32 abx = bx - ax;
            const f32 aby = by - ay;
            const f32 lenSq = abx * abx + aby * aby;

            f32 closestX = ax;
            f32 closestY = ay;

            if(lenSq > 0.0f){

                const f32 apx = mouse.x - ax;
                const f32 apy = mouse.y - ay;
                const f32 t = std::clamp((apx * abx + apy * aby) / lenSq, 0.0f, 1.0f);
                closestX = ax + t * abx;
                closestY = ay + t * aby;
            }

            const f32 dx = mouse.x - closestX;
            const f32 dy = mouse.y - closestY;

            const f32 halfThickness = std::max(line.thickness * 0.5f, kPointHitRadius);

            return (dx * dx + dy * dy) <= (halfThickness * halfThickness);
        }

        inline constexpr bool hitCircle(const Circle& circle, Vec2f mouse){

            if(circle.radius <= 0.0f) return false;

            return (mouse.x * mouse.x + mouse.y * mouse.y) <= (circle.radius * circle.radius);
        }

        inline constexpr bool hitTriangle(const Triangle& tri, Vec2f mouse){

            const Vec2f a{static_cast<f32>(tri.a.x), static_cast<f32>(tri.a.y)};
            const Vec2f b{static_cast<f32>(tri.b.x), static_cast<f32>(tri.b.y)};
            const Vec2f c{static_cast<f32>(tri.c.x), static_cast<f32>(tri.c.y)};

            const f32 c1 = cross2D({b.x - a.x, b.y - a.y}, {mouse.x - a.x, mouse.y - a.y});
            const f32 c2 = cross2D({c.x - b.x, c.y - b.y}, {mouse.x - b.x, mouse.y - b.y});
            const f32 c3 = cross2D({a.x - c.x, a.y - c.y}, {mouse.x - c.x, mouse.y - c.y});

            constexpr f32 kEpsilon = 1e-5f;

            const bool hasNegative = (c1 < -kEpsilon) || (c2 < -kEpsilon) || (c3 < -kEpsilon);
            const bool hasPositive = (c1 >  kEpsilon) || (c2 >  kEpsilon) || (c3 >  kEpsilon);


            const f32 doubleArea = std::abs(cross2D({b.x - a.x, b.y - a.y}, {c.x - a.x, c.y - a.y}));

            if(doubleArea <= kEpsilon) return false;
            
            return !(hasNegative && hasPositive);
        }

        inline constexpr bool hitRectangle(const Rectangle& rect, Vec2f mouse){

            const f32 halfW = static_cast<f32>(rect.dimensions.x) * 0.5f;
            const f32 halfH = static_cast<f32>(rect.dimensions.y) * 0.5f;

            if(halfW <= 0.0f || halfH <= 0.0f) return false;

            return std::abs(mouse.x) <= halfW && std::abs(mouse.y) <= halfH;
        }

        inline constexpr bool hitEllipse(const Ellipse& ellipse, Vec2f mouse){

            if(ellipse.radiusH <= 0.0f || ellipse.radiusV <= 0.0f) return false;

            const f32 nx = mouse.x / ellipse.radiusH;
            const f32 ny = mouse.y / ellipse.radiusV;
            return (nx * nx + ny * ny) <= 1.0f;
        }

        inline constexpr bool hitRegularPolygon(const Polygon& poly, Vec2f mouse){

            if(poly.sides < 3 || poly.radius <= 0.0f) return false;

            //asumes the polygon is centered at (0,0)
            const int n = poly.sides;
            const f32 step = (2.0f * std::numbers::pi_v<f32>) / static_cast<f32>(n);

            bool inside = false;

            for(int x = 0, j = n - 1; x < n; j = x++){

                const f32 angleI = step * static_cast<f32>(x);
                const f32 angleJ = step * static_cast<f32>(j);

                const f32 xi = std::cos(angleI) * poly.radius;
                const f32 yi = std::sin(angleI) * poly.radius;
                const f32 xj = std::cos(angleJ) * poly.radius;
                const f32 yj = std::sin(angleJ) * poly.radius;

                const bool intersects = ((yi > mouse.y) != (yj > mouse.y)) && (mouse.x < (xj - xi) * (mouse.y - yi) / ((yj - yi) + 1e-7f) + xi);

                if(intersects) inside = !inside;
            }

            return inside;
        }
 }