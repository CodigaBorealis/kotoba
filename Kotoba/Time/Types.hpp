#pragma once
#include "Kotoba/Core/Types.hpp"
#include <chrono>
#include <ratio>
namespace Kotoba{

    using Nanoseconds = std::chrono::duration<f32, std::nano>;
    using Microseconds = std::chrono::duration<f32, std::micro>;
    using Milliseconds = std::chrono::duration<f32, std::milli>;
    using Seconds = std::chrono::duration<f32>;
    using Minutes = std::chrono::duration<f32, std::ratio<60>>;
    using Hours = std::chrono::duration<f32, std::ratio<3600>>;
}