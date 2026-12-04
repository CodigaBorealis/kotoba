#include "Kotoba/Systems/Platform/TimeInfo.hpp"
#include <chrono>

namespace Kotoba{

    namespace {
        /**
        - Returns the current system clock time point.
        - @return Current time point from `std::chrono::system_clock`.
        */
        auto nowSystem(){

            return std::chrono::system_clock::now();
        }
        /**
        - Formats a signed duration offset as `±HH:MM`.
        - @param offset Signed time zone offset duration.
        - @return Formatted offset string such as `+02:00` or `-07:00`.
        */
        std::string formatOffset(std::chrono::seconds offset){

            const char sign = offset.count() < 0 ? '-' : '+';
        
            const auto absSec = std::chrono::abs(offset);

            const auto hours = std::chrono::duration_cast<std::chrono::hours>(absSec);

            const auto minutes = std::chrono::duration_cast<std::chrono::minutes>(absSec - hours);

            return std::format("{}{:02}:{:02}", sign, hours.count(), minutes.count());
        }
    }
    /**
    - Returns the current local date and time formatted as `YYYY-MM-DD HH:MM:SS`.
    - @return Formatted local date-time string truncated to whole seconds.
    */
    std::string TimeInfo::dateTime() const{

        const auto timePoint = nowSystem();

        const std::chrono::zoned_time localTimePoint{std::chrono::current_zone(), timePoint};

        const auto secondsTimePoint = std::chrono::floor<std::chrono::seconds>(localTimePoint.get_local_time());

        return std::format("{:%F %T}", secondsTimePoint);
    }   
    /**
    - Returns the current UTC date and time formatted as `YYYY-MM-DD HH:MM:SSZ`.
    - @return Formatted UTC date-time string truncated to whole seconds.
    */
    std::string TimeInfo::currentUTCTime() const{

        const auto secondsTimePoint = std::chrono::floor<std::chrono::seconds>(nowSystem());

        return std::format("{:%F %TZ}", secondsTimePoint);
    }
    /**
    - Returns the current Unix timestamp in seconds since the epoch.
    - @return Elapsed seconds since epoch, or `0` if before epoch.
    */
    u64 TimeInfo::unixTimeStamp() const{

        const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(nowSystem().time_since_epoch());

        return seconds.count() > 0 ? static_cast<u64>(seconds.count()) : 0ULL;
    }
    /**
    - Returns elapsed monotonic time in nanoseconds from `std::chrono::steady_clock`.
    - @return Monotonic nanosecond count since epoch, or `0` if non-positive.
    */
    u64 TimeInfo::monotonicTime() const{

        const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch());

        return ns.count() > 0 ? static_cast<u64>(ns.count()) : 0ULL;
    }
    /**
    - Returns the current local time zone UTC offset formatted as `±HH:MM`.
    - @return Formatted UTC offset string for the active system time zone.
    */
    std::string TimeInfo::timeZoneOffset() const{

        const auto timePoint = nowSystem();

        const auto info = std::chrono::current_zone()->get_info(timePoint);

        return formatOffset(std::chrono::duration_cast<std::chrono::seconds>(info.offset));
    }
    /**
    - Returns the current local calendar date formatted as `YYYY-MM-DD`.
    - @return Formatted local date string.
    */
    std::string TimeInfo::currentDate() const{

        const auto timePoint = nowSystem();

        const std::chrono::zoned_time localTp{std::chrono::current_zone(), timePoint};

        const auto daysTimePoint = std::chrono::floor<std::chrono::days>(localTp.get_local_time());

        return std::format("{:%F}", daysTimePoint);
    }
    /**
    - Returns the current local time of day formatted as `HH:MM:SS`.
    - @return Formatted local time string truncated to whole seconds.
    */
    std::string TimeInfo::currentTime() const{

        const auto timePoint = nowSystem();

        const std::chrono::zoned_time localTp{std::chrono::current_zone(), timePoint};

        const auto SecondsTimePoint = std::chrono::floor<std::chrono::seconds>(localTp.get_local_time());

        const auto dayTimePoint = std::chrono::floor<std::chrono::days>(SecondsTimePoint);

        const std::chrono::hh_mm_ss result{SecondsTimePoint - dayTimePoint};

        return std::format("{:%T}", result);
    }

}