#pragma once
#include <numbers>
#include <limits>
#include "Kotoba/Core/Types.hpp"
//Undefine PI to prevent collisions with the PI constant.
//WARNING: This also removes any previously defined PI macro.
#ifdef PI
#undef PI
#endif

namespace Kotoba::Math{
    //Math constants
    inline constexpr f64 EULER{std::numbers::e};//Euler's number
    inline constexpr f64 LOG_2_E{std::numbers::log2e};//Logarithm base 2 of euler's number
    inline constexpr f64 LOG_10_E{std::numbers::log10e};//Logarithm base 10 of euler's number
    inline constexpr f64 PI{std::numbers::pi};//64 bit floating point version of pi
    inline constexpr f32 PI_F{std::numbers::pi_v<f32>};//32 bit floating point version of pi
    inline constexpr f64 INV_PI{std::numbers::inv_pi};//Inverse of pi(1 / pi)
    inline constexpr f64 INV_SQRT_PI{std::numbers::inv_sqrtpi};//Reciprocal square root of pi
    inline constexpr f64 INV_SQRT_3{std::numbers::inv_sqrt3};//Reciprocal square root  of 3
    inline constexpr f64 LN_2{std::numbers::ln2};//Natural logarithm of 2
    inline constexpr f64 LN_10{std::numbers::ln10};//Natural logarithm of 10
    inline constexpr f64 SQRT_2{std::numbers::sqrt2};//Square root of two
    inline constexpr f64 SQRT_3{std::numbers::sqrt3};//Square root of three
    inline constexpr f64 EGAMMA{std::numbers::egamma};//Euler–Mascheroni constant
    inline constexpr f64 PHI{std::numbers::phi};//Golden ratio

    //Numeric limits

    /*
    MAX = maximum finite positive value
    MIN = minimum positive normalized value
    LOWEST = minimum finite negative value
    EPSILON = Difference between 1.0 and the next representable value.
    */
    //64 bit int
    inline constexpr i64 MAX_INT_64{std::numeric_limits<i64>::max()};
    inline constexpr i64 MIN_INT_64 = std::numeric_limits<i64>::min();

    //32 bit int
    inline constexpr i32 MAX_INT_32{std::numeric_limits<i32>::max()};
    inline constexpr i32 MIN_INT_32{std::numeric_limits<i32>::min()};

    //unsigned int
    inline constexpr u64 MAX_UNSIGNED_INT_64{std::numeric_limits<u64>::max()};
    inline constexpr u32 MAX_UNSIGNED_INT_32{std::numeric_limits<u32>::max()};

    //64 bit float
    inline constexpr f64 MAX_FLOAT_64{std::numeric_limits<f64>::max()};
    inline constexpr f64 MIN_FLOAT_64{std::numeric_limits<f64>::min()};
    inline constexpr f64 LOWEST_FLOAT_64{std::numeric_limits<f64>::lowest()};
    inline constexpr f64 FLOAT_EPSILON_64{std::numeric_limits<f64>::epsilon()};

    //32 bit float
    inline constexpr f32 MAX_FLOAT_32{std::numeric_limits<f32>::max()};
    inline constexpr f32 MIN_FLOAT_32{std::numeric_limits<f32>::min()};
    inline constexpr f32 LOWEST_FLOAT_32{std::numeric_limits<f32>::lowest()};
    inline constexpr f32 FLOAT_EPSILON_32{std::numeric_limits<f32>::epsilon()};

    //Special float values

    inline constexpr f64 FLOAT_INFINITY{std::numeric_limits<f64>::infinity()};//Positive infinity
    inline constexpr f64 FLOAT_NAN{std::numeric_limits<f64>::quiet_NaN()};//Not a number
}