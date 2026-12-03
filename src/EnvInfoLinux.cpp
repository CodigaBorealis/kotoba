#include "Kotoba/Systems/Platform/EnvInfo.hpp"
#include <cstdlib>
#include <filesystem>
#include <pwd.h>
#include <string>
#include <string_view>
#include <unistd.h>

namespace Kotoba {

    namespace{

        std::string envNonEmpty(const char* var){

            if(!var) return {};

            if(const char* val = std::getenv(var); val && *val != '\0') return val;
            
            return {};
        }

        std::string homeFallback(){

            if(const std::string home = envNonEmpty("HOME"); !home.empty()) return home;
            
            if(const passwd* pw = getpwuid(geteuid()); pw && pw->pw_dir && *pw->pw_dir != '\0') return pw->pw_dir;
            
            return {};
        }

        std::string xdgOrHomeSubdir(const char* xdgVar, std::string_view fallbackRelPath){

            if(const std::string xdg = envNonEmpty(xdgVar); !xdg.empty()) return xdg;
            
            const std::string home = homeFallback();

            if(home.empty()) return {};
            
            return (std::filesystem::path(home) / fallbackRelPath).string();
        }

    }

    std::string EnvInfo::homeDirectory() const{

        return homeFallback();
    }

    std::string EnvInfo::documentsDirectory() const{

        return xdgOrHomeSubdir("XDG_DOCUMENTS_DIR", "Documents");
    }

    std::string EnvInfo::desktopDirectory() const{

        return xdgOrHomeSubdir("XDG_DESKTOP_DIR", "Desktop");
    }

    std::string EnvInfo::applicationDataDirectory() const{

        return xdgOrHomeSubdir("XDG_DATA_HOME", ".local/share");
    }

    std::string EnvInfo::applicationConfigDirectory() const{

        return xdgOrHomeSubdir("XDG_CONFIG_HOME", ".config");
    }

    std::string EnvInfo::temporaryDirectory() const{

        if(const std::string tmp = envNonEmpty("TMPDIR"); !tmp.empty()) return tmp;
        
        return "/tmp";
    }

    std::string EnvInfo::executableDirectory() const{

        std::error_code ec{};

        const auto exePath = std::filesystem::read_symlink("/proc/self/exe", ec);

        if(ec) return {};

        return exePath.parent_path().string();
    }

    std::string EnvInfo::getEnvironmentVariable(std::string_view name) const{

        if (name.empty()) return {};

        std::string key(name);
        
        return envNonEmpty(key.c_str());
    }

}