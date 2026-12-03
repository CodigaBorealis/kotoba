#include "Kotoba/Systems/Time/TimeSubsystem.hpp"

namespace Kotoba{

    void TimeSubsystem::update(){

        internalClock.tick();

        accumulator += internalClock.deltaTime();
    }

    bool TimeSubsystem::shouldUpdate() const{

        return accumulator >= updateInterval;
    }

    void TimeSubsystem::consumeUpdate(){

        accumulator -= updateInterval;
    }

    Clock& TimeSubsystem::clock(){

        return internalClock;
    }

    void TimeSubsystem::setUpdateInterval(Seconds seconds){

        updateInterval = seconds;
    }

    Seconds TimeSubsystem::fixedDeltaTime(){

        return updateInterval;
    }

}