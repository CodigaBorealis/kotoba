#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Constants.hpp"

namespace Kotoba::Math{

    inline constexpr f32 DegreesToRadians(f32 degrees){

        return degrees * (PI_F / 180.0f);
    }

    inline constexpr f32 radiansToDegrees(f32 radians){

        return radians * (180.0f / PI_F);
    }

    inline constexpr f64 DegreesToRadians(f64 degrees){

        return degrees * (PI_ / 180.0);
    }   
    
    inline constexpr f64 RadiansToDegrees(f64 radians){

        return radians * (180.0 / PI_);
    }    
}