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

    std::string SystemInfo::osVersion() const{

        utsname uts{};

        if(uname(&uts) != 0) return {};

        return uts.release;
    }

    std::string SystemInfo::cpuArquitecture() const{

        utsname uts{};

        if(uname(&uts) != 0) return {};

        return uts.machine;
    }

    std::string SystemInfo::hostName() const{

        char buf[256]{};

        if(gethostname(buf, sizeof(buf)) != 0) return {};

        buf[sizeof(buf) - 1] = '\0';

        return buf;
    }

    std::string SystemInfo::username() const{

        if(const passwd* pw = getpwuid(geteuid()); pw && pw->pw_name) return pw->pw_name;
        
        if(const char* envUser = std::getenv("USER"); envUser && *envUser != '\0') return envUser;
        
        return {};
    }

    std::string SystemInfo::computerName() const{

        utsname uts{};

        if(uname(&uts) != 0) return hostName();

        return uts.nodename;
    }

    std::string SystemInfo::locale() const{

        std::string raw = rawLocaleString();

        if(auto dot = raw.find('.'); dot != std::string::npos) raw = raw.substr(0, dot);
        
        return raw;
    }

    std::string SystemInfo::language() const{

        std::string loc = locale();

        auto sep = loc.find_first_of("_-");

        return sep == std::string::npos ? loc : loc.substr(0, sep);
    }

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

    u64 SystemInfo::cpuCount() const{

        long count = sysconf(_SC_NPROCESSORS_ONLN);

        return count > 0 ? static_cast<u64>(count) : 0;
    }

    u64 SystemInfo::ram() const{

        return readMeminfoKb("MemTotal:");
    }

    u64 SystemInfo::availableRam() const{
        
        return readMeminfoKb("MemAvailable:");
    }

} 