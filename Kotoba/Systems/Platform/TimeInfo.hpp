#pragma once
#include "Kotoba/Core/Types.hpp"
#include <string>

namespace Kotoba{

    class TimeInfo{

        public:

        std::string dateTime() const;
        std::string currentUTCTime() const;
        u64 unixTimeStamp() const;
        u64 monotonicTime() const;
        std::string timeZoneOffset() const;
        std::string currentDate() const;
        std::string currentTime() const;
    };
}