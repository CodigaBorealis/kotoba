#include "Kotoba/Systems/Platform/EnvInfo.hpp"
#include <cstdlib>
#include <filesystem>
#include <pwd.h>
#include <string>
#include <string_view>
#include <unistd.h>

namespace Kotoba {

    namespace{
        /**
        - Reads an environment variable and returns it if non-null and non-empty.
        - @param var Environment variable name.
        - @return Environment variable value, or an empty string if unset or empty.
        */
        std::string envNonEmpty(const char* var){

            if(!var) return {};

            if(const char* val = std::getenv(var); val && *val != '\0') return val;
            
            return {};
        }
        /**
        - Resolves the current user's home directory on POSIX systems.
        - Checks `HOME` first, then falls back to the password database entry for `geteuid()`.
        - @return Home directory path, or an empty string if unavailable.
        */
        std::string homeFallback(){

            if(const std::string home = envNonEmpty("HOME"); !home.empty()) return home;
            
            if(const passwd* pw = getpwuid(geteuid()); pw && pw->pw_dir && *pw->pw_dir != '\0') return pw->pw_dir;
            
            return {};
        }
        /**
        - Resolves an XDG base directory variable or a subdirectory under the user's home directory.
        - @param xdgVar XDG environment variable name to check first.
        - @param fallbackRelPath Relative path under `homeFallback()` if `xdgVar` is unset or empty.
        - @return Resolved directory path, or an empty string if neither can be determined.
        */
        std::string xdgOrHomeSubdir(const char* xdgVar, std::string_view fallbackRelPath){

            if(const std::string xdg = envNonEmpty(xdgVar); !xdg.empty()) return xdg;
            
            const std::string home = homeFallback();

            if(home.empty()) return {};
            
            return (std::filesystem::path(home) / fallbackRelPath).string();
        }

    }
    /**
    - Returns the current user's home directory path on POSIX systems.
    - @return Home directory path, or an empty string if unavailable.
    */
    std::string EnvInfo::homeDirectory() const{

        return homeFallback();
    }
    /**
    - Returns the user's documents directory path on POSIX systems.
    - Checks `XDG_DOCUMENTS_DIR` and falls back to `<home>/Documents`.
    - @return Documents directory path, or an empty string if unavailable.
    */
    std::string EnvInfo::documentsDirectory() const{

        return xdgOrHomeSubdir("XDG_DOCUMENTS_DIR", "Documents");
    }
    /**
    - Returns the user's desktop directory path on POSIX systems.
    - Checks `XDG_DESKTOP_DIR` and falls back to `<home>/Desktop`.
    - @return Desktop directory path, or an empty string if unavailable.
    */
    std::string EnvInfo::desktopDirectory() const{

        return xdgOrHomeSubdir("XDG_DESKTOP_DIR", "Desktop");
    }
    /**
    - Returns the user's application data directory path on POSIX systems.
    - Checks `XDG_DATA_HOME` and falls back to `<home>/.local/share`.
    - @return Application data directory path, or an empty string if unavailable.
    */
    std::string EnvInfo::applicationDataDirectory() const{

        return xdgOrHomeSubdir("XDG_DATA_HOME", ".local/share");
    }
    /**
    - Returns the user's application configuration directory path on POSIX systems.
    - Checks `XDG_CONFIG_HOME` and falls back to `<home>/.config`.
    - @return Application configuration directory path, or an empty string if unavailable.
    */
    std::string EnvInfo::applicationConfigDirectory() const{

        return xdgOrHomeSubdir("XDG_CONFIG_HOME", ".config");
    }
    /**
    - Returns the temporary directory path on POSIX systems.
    - Checks `TMPDIR` and falls back to `/tmp`.
    - @return Temporary directory path.
    */
    std::string EnvInfo::temporaryDirectory() const{

        if(const std::string tmp = envNonEmpty("TMPDIR"); !tmp.empty()) return tmp;
        
        return "/tmp";
    }
    /**
    - Returns the directory containing the running executable on Linux.
    - Resolves the `/proc/self/exe` symlink and returns its parent directory.
    - @return Executable directory path, or an empty string if `/proc/self/exe` cannot be read.
    */
    std::string EnvInfo::executableDirectory() const{

        std::error_code ec{};

        const auto exePath = std::filesystem::read_symlink("/proc/self/exe", ec);

        if(ec) return {};

        return exePath.parent_path().string();
    }
    /**
    - Returns the value of a named environment variable.
    - @param name Name of the environment variable to look up.
    - @return Environment variable value, or an empty string if `name` is empty or unset.
    */
    std::string EnvInfo::getEnvironmentVariable(std::string_view name) const{

        if(name.empty()) return {};

        std::string key(name);
        
        return envNonEmpty(key.c_str());
    }

}