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
            
            return timeInfo;

        }

        EnvInfo& env(){

            return envInfo;
        }

        private:

        SystemInfo systemInfo{};
        TimeInfo timeInfo{};
        EnvInfo envInfo{};
    };

}