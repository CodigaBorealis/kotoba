#include "Kotoba/Systems/Platform/SystemInfo.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <pwd.h>
#include <string>
#include <string_view>
#include <sys/utsname.h>
#include <unistd.h>

namespace Kotoba{

    namespace{

        u64 readMeminfoKb(std::string_view key){

            std::ifstream file("/proc/meminfo");

            std::string line{};

            while(std::getline(file, line)){

                if(line.starts_with(key)){

                    size_t pos = key.size();

                    while(pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')){
                        
                        ++pos;
                    }

                    u64 kb = 0;

                    try{

                        kb = std::stoull(line.substr(pos));

                    }catch (...){

                        return 0;
                    }

                    return kb * 1024ULL;
                }
            }

            return 0;
        }

        std::string rawLocaleString(){

            for(const char* var : {"LC_ALL", "LC_MESSAGES", "LANG"}){

                if(const char* val = std::getenv(var); val && *val != '\0'){

                    return val;
                }
            }

            return {};
        }

    }
    /**
    - Returns the operating system name from `/etc/os-release`.
    - @return Parsed `NAME` field if present, or `"Linux"` as a fallback.
    */
    std::string SystemInfo::os() const{

        std::ifstream file("/etc/os-release");

        std::string line{};

        while(std::getline(file, line)){

            constexpr std::string_view prefix = "NAME=";

            if(line.starts_with(prefix)){

                std::string val = line.substr(prefix.size());

                if(val.size() >= 2 && val.front() == '"' && val.back() == '"') val = val.substr(1, val.size() - 2);
                
                return val;
            }
        }

        return "Linux";
    }
    /**
    - Returns the kernel release string on Linux.
    - @return Kernel release from `uname`, or an empty string on failure.
    */
    std::string SystemInfo::osVersion() const{

        utsname uts{};

        if(uname(&uts) != 0) return {};

        return uts.release;
    }
    /**
    - Returns the CPU architecture name on Linux.
    - @return Machine architecture from `uname`, or an empty string on failure.
    */
    std::string SystemInfo::cpuArquitecture() const{

        utsname uts{};

        if(uname(&uts) != 0) return {};

        return uts.machine;
    }
    /**
    - Returns the system host name on Linux.
    - @return Host name from `gethostname`, or an empty string on failure.
    */
    std::string SystemInfo::hostName() const{

        char buf[256]{};

        if(gethostname(buf, sizeof(buf)) != 0) return {};

        buf[sizeof(buf) - 1] = '\0';

        return buf;
    }
    /**
    - Returns the current user's account name on Linux.
    - Checks the password entry for the effective UID first, then the `USER` environment variable.
    - @return Account name, or an empty string if unavailable.
    */
    std::string SystemInfo::username() const{

        if(const passwd* pw = getpwuid(geteuid()); pw && pw->pw_name) return pw->pw_name;
        
        if(const char* envUser = std::getenv("USER"); envUser && *envUser != '\0') return envUser;
        
        return {};
    }
    /**
    - Returns the node name of the machine on Linux.
    - @return Node name from `uname`, falling back to `hostName()` if `uname` fails.
    */
    std::string SystemInfo::computerName() const{

        utsname uts{};

        if(uname(&uts) != 0) return hostName();

        return uts.nodename;
    }
    /**
    - Returns the active locale identifier without its character encoding suffix.
    - @return Locale string before `.` from `LC_ALL`, `LC_MESSAGES`, or `LANG`, or empty if unset.
    */
    std::string SystemInfo::locale() const{

        std::string raw = rawLocaleString();

        if(auto dot = raw.find('.'); dot != std::string::npos) raw = raw.substr(0, dot);
        
        return raw;
    }
    /**
    - Returns the primary language subtag from the current locale.
    - @return Substring before `_` or `-` in `locale()`, or the full locale if no separator exists.
    */
    std::string SystemInfo::language() const{

        std::string loc = locale();

        auto sep = loc.find_first_of("_-");

        return sep == std::string::npos ? loc : loc.substr(0, sep);
    }
    /**
    - Returns the active time zone identifier on Linux.
    - Checks `TZ` first, then extracts the zone name after `/zoneinfo/` from `/etc/localtime`.
    - @return Time zone identifier, or an empty string if it cannot be determined.
    */
    std::string SystemInfo::timeZone() const{

        if(const char* tz = std::getenv("TZ"); tz && *tz != '\0') return tz;
        
        std::error_code ec{};

        auto target = std::filesystem::read_symlink("/etc/localtime", ec);

        if(!ec){

            std::string s = target.generic_string();

            constexpr std::string_view marker = "/zoneinfo/";
            
            if(auto pos = s.find(marker); pos != std::string::npos) return s.substr(pos + marker.size());
            
        }

        return {};
    }
    /**
    - Returns the number of online logical processors on Linux.
    - @return Logical CPU count, or `0` if `_SC_NPROCESSORS_ONLN` is unavailable.
    */
    u64 SystemInfo::cpuCount() const{

        long count = sysconf(_SC_NPROCESSORS_ONLN);

        return count > 0 ? static_cast<u64>(count) : 0;
    }
    /**
    - Returns total physical memory in bytes from `/proc/meminfo`.
    - @return Total RAM in bytes (`MemTotal` converted from KiB), or `0` on failure.
    */
    u64 SystemInfo::ram() const{

        return readMeminfoKb("MemTotal:");
    }
    /**
    - Returns available physical memory in bytes from `/proc/meminfo`.
    - @return Available RAM in bytes (`MemAvailable` converted from KiB), or `0` on failure.
    */
    u64 SystemInfo::availableRam() const{
        
        return readMeminfoKb("MemAvailable:");
    }

} 