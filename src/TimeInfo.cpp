#include "Kotoba/Systems/Platform/TimeInfo.hpp"
#include <chrono>

namespace Kotoba{

    namespace {
        
        auto nowSystem(){

            return std::chrono::system_clock::now();
        }

        std::string formatOffset(std::chrono::seconds offset){

            const char sign = offset.count() < 0 ? '-' : '+';
        
            const auto absSec = std::chrono::abs(offset);

            const auto hours = std::chrono::duration_cast<std::chrono::hours>(absSec);

            const auto minutes = std::chrono::duration_cast<std::chrono::minutes>(absSec - hours);

            return std::format("{}{:02}:{:02}", sign, hours.count(), minutes.count());
        }
    }

    std::string TimeInfo::dateTime() const{

        const auto timePoint = nowSystem();

        const std::chrono::zoned_time localTimePoint{std::chrono::current_zone(), timePoint};

        const auto secondsTimePoint = std::chrono::floor<std::chrono::seconds>(localTimePoint.get_local_time());

        return std::format("{:%F %T}", secondsTimePoint);
    }   

    std::string TimeInfo::currentUTCTime() const{

        const auto secondsTimePoint = std::chrono::floor<std::chrono::seconds>(nowSystem());

        return std::format("{:%F %TZ}", secondsTimePoint);
    }

    u64 TimeInfo::unixTimeStamp() const{

        const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(nowSystem().time_since_epoch());

        return seconds.count() > 0 ? static_cast<u64>(seconds.count()) : 0ULL;
    }

    u64 TimeInfo::monotonicTime() const{

        const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch());

        return ns.count() > 0 ? static_cast<u64>(ns.count()) : 0ULL;
    }

    std::string TimeInfo::timeZoneOffset() const{

        const auto timePoint = nowSystem();

        const auto info = std::chrono::current_zone()->get_info(timePoint);

        return formatOffset(std::chrono::duration_cast<std::chrono::seconds>(info.offset));
    }

    std::string TimeInfo::currentDate() const{

        const auto timePoint = nowSystem();

        const std::chrono::zoned_time localTp{std::chrono::current_zone(), timePoint};

        const auto daysTimePoint = std::chrono::floor<std::chrono::days>(localTp.get_local_time());

        return std::format("{:%F}", daysTimePoint);
    }

    std::string TimeInfo::currentTime() const{

        const auto timePoint = nowSystem();

        const std::chrono::zoned_time localTp{std::chrono::current_zone(), timePoint};

        const auto SecondsTimePoint = std::chrono::floor<std::chrono::seconds>(localTp.get_local_time());

        const auto dayTimePoint = std::chrono::floor<std::chrono::days>(SecondsTimePoint);

        const std::chrono::hh_mm_ss result{SecondsTimePoint - dayTimePoint};

        return std::format("{:%T}", result);
    }

}