#pragma once

#include "Kotoba/Systems/Platform/SystemInfo.hpp"
#include "Kotoba/Systems/Platform/TimeInfo.hpp"
#include "Kotoba/Systems/Platform/EnvInfo.hpp"

namespace Kotoba{

    class PlatformSubsystem{

        public:

        const SystemInfo& system() const{

            return systemInfo;
        }

        const TimeInfo& systemClock() const{
            
            return TimeInfo;

        }

        const EnvInfo& env() const{

            return envInfo;
        }

        private:

        SystemInfo systemInfo{};
        TimeInfo TimeInfo{};
        EnvInfo envInfo{};
    };

}