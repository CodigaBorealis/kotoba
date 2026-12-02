#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Constants.hpp"

namespace Kotoba::Math{

    constexpr f32 DegreesToRadians(f32 degrees){

        return degrees * (PI_F / 180.0f);
    }

    constexpr f32 radiansToDegrees(f32 radians){

        return radians * (180.0f / PI_F);
    }

    constexpr f64 DegreesToRadians(f64 degrees){

        return degrees * (PI / 180.0);
    }   
    
    constexpr f64 RadiansToDegrees(f64 radians){

        return radians * (180.0 / PI);
    }    
}