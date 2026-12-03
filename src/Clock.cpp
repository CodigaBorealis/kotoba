#include "Kotoba/Systems/Time/Clock.hpp"
#include "Kotoba/Core/Raylib.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Core/Types.hpp"
#include <cmath>

namespace Kotoba{
    /**
    - Advances scaled and unscaled frame delta and elapsed times using the
    - latest frame time from Raylib.
    */
    void Clock::tick(){

        const f32 tick = ::GetFrameTime();

        dTime = Seconds{tick * rate};
        eTime += dTime;

        unscaledDTime = Seconds{tick};
        unscaledETime += unscaledDTime;
    }
    /**
    - Returns the scaled delta time for the most recent frame.
    - @return Scaled frame delta time in seconds.
    */
    Seconds Clock::deltaTime() const{

        return dTime;
    };
    /**
    - Returns the total accumulated scaled elapsed time.
    - @return Scaled elapsed time in seconds.
    */
    Seconds Clock::elapsedTime() const{

        return eTime;
    }
    /**
    - Returns the unscaled delta time for the most recent frame.
    - @return Unscaled frame delta time in seconds.
    */
    Seconds Clock::unscaledDeltaTime() const{

        return unscaledDTime;
    }
    /**
    - Returns the total accumulated unscaled elapsed time.
    - @return Unscaled elapsed time in seconds.
    */
    Seconds Clock::unscaledElapsedTime() const{

        return unscaledETime;
    }
    /**
    - Sets the time scale multiplier applied to frame delta time.
    - @param rate Non-negative finite time scale factor.
    - @throws TimeException If rate is not finite or is less than 0.0.
    */
    void Clock::setTimeScale(f32 rate){

        if(!std::isfinite(rate)) throw TimeException("Time scale must be a finite number", ErrorCode::InvalidArgument);
        
        if(rate < 0.0f) throw TimeException("Time scale must be >= 0.0", ErrorCode::InvalidArgument);

        this->rate = rate;
    }
}