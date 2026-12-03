#pragma once

#include "Kotoba/Systems/Platform/SystemInfo.hpp"
#include "Kotoba/Systems/Platform/TimeInfo.hpp"
#include "Kotoba/Systems/Platform/EnvInfo.hpp"

namespace Kotoba{

    class PlatformSubsystem{

        public:

        SystemInfo& system(){

            return systemInfo;
        }

        TimeInfo& systemClock(){
            
            return TimeInfo;

        }

        EnvInfo& env(){

            return envInfo;
        }

        private:

        SystemInfo systemInfo{};
        TimeInfo TimeInfo{};
        EnvInfo envInfo{};
    };

}