#pragma once
#include <string>

namespace Kotoba{

    class EnvInfo{

        public:

        std::string homeDirectory() const;
        std::string documentsDirectory() const;
        std::string desktopDirectory() const;
        std::string applicationDataDirectory() const;
        std::string applicationConfigDirectory() const;
        std::string temporaryDirectory() const;
        std::string executableDirectory() const;
        std::string getEnvironmentVariable(std::string_view) const;
        private:

    };
}