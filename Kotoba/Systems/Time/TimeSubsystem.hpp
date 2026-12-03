#pragma once
#include "Kotoba/Systems/Time/Clock.hpp"
namespace Kotoba{

    class TimeSubsystem{

        public:

        void update();
        bool shouldUpdate() const;
        void consumeUpdate();
        void setUpdateInterval(Seconds seconds);
        Seconds fixedDeltaTime();
        Clock& clock();


        private:

        Clock internalClock;
        Seconds accumulator{0};
        Seconds updateInterval{1.0 / 60.0};
    };
}