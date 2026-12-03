#pragma once
#include "Kotoba/Core/Types.hpp"
#include <string>

namespace Kotoba{

    class SystemInfo{

        public:

        std::string os() const;
        std::string osVersion() const;
        std::string cpuArquitecture() const;
        std::string hostName() const;
        std::string username() const;
        std::string computerName() const;
        std::string locale() const;
        std::string language() const;
        std::string timeZone() const;
        u64 cpuCount() const;
        u64 ram() const;
        u64 availableRam() const;

        private:


    };  
}