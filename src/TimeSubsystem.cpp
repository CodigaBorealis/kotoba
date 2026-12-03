#include "Kotoba/Systems/Time/TimeSubsystem.hpp"

namespace Kotoba{
    /**
    - Ticks the internal clock and accumulates frame delta time toward the
    - fixed update interval.
    */
    void TimeSubsystem::update(){

        internalClock.tick();

        accumulator += internalClock.deltaTime();
    }
    /**
    - Checks whether enough accumulated time has elapsed for a fixed update
    - step.
    - @return True if accumulator is greater than or equal to updateInterval.
    */
    bool TimeSubsystem::shouldUpdate() const{

        return accumulator >= updateInterval;
    }
    /**
    - Consumes one fixed update interval from the time accumulator.
    */
    void TimeSubsystem::consumeUpdate(){

        accumulator -= updateInterval;
    }
    /**
    - Returns a reference to the subsystem's internal clock.
    - @return Reference to the Clock instance.
    */
    Clock& TimeSubsystem::clock(){

        return internalClock;
    }
    /**
    - Sets the fixed timestep interval used for fixed updates.
    - @param seconds Fixed update interval in seconds.
    */
    void TimeSubsystem::setUpdateInterval(Seconds seconds){

        updateInterval = seconds;
    }
    /**
    - Returns the configured fixed update delta time.
    - @return Fixed update interval in seconds.
    */
    Seconds TimeSubsystem::fixedDeltaTime(){

        return updateInterval;
    }

}