#include "Kotoba/Utils/StringUtils.hpp"
#include <algorithm>
#include <cctype>

namespace Kotoba::Utils{
    /**
    - Returns a copy of a string with all ASCII characters converted to
    - uppercase.
    - @param s Input string to convert.
    - @return Uppercase copy of s.
    */
    std::string toUpper(const std::string& s){

        std::string copy = s;

        std::transform(copy.begin(), copy.end(), copy.begin(), [](unsigned char c) {

            return static_cast<char>(std::toupper(c));
        });

        return copy;
    }
    /**
    - Returns a copy of a string with all ASCII characters converted to
    - lowercase.
    - @param s Input string to convert.
    - @return Lowercase copy of s.
    */
    std::string toLower(const std::string& s){

        std::string copy = s;

        std::transform(copy.begin(), copy.end(), copy.begin(), [](unsigned char c) {

                return static_cast<char>(std::tolower(c));
        });

        return copy;

    }
}