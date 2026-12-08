#pragma once
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Resources/Filesystem/ByteReader.hpp"
#include <filesystem>
#include <fstream>
#include <optional>
#include <utility>

namespace Kotoba{

    class NativeFilesystem{

        public:

        NativeFilesystem() = delete;

        constexpr NativeFilesystem(std::filesystem::path virtualRoot)
            :
            virtualRoot(std::move(virtualRoot))
            {
                if(this->virtualRoot.empty()) throw Kotoba::InitializationException("Project root cannot be empty", ErrorCode::InvalidArgument);
            }

        std::optional<std::ifstream> openFile(const std::filesystem::path& filePath) const;
        //Loading
        bool exists(const std::filesystem::path& file) const;//returns true if the given path exists within the virtual root of the project
        std::optional<std::filesystem::path> resolve(const std::filesystem::path& file) const;//returns the location of the file if it could be found, nullopt otherwise

        //File manipulation
        bool create(const std::filesystem::path& location, std::string_view contents);//creates a file at the given location relative to the virtual root
        bool copy(const std::filesystem::path& source, const std::filesystem::path& destinationDirectory);//Copies a file to the given destination
        bool move(const std::filesystem::path& source, const std::filesystem::path& destinationDirectory);//Moves a file to the given destination
        bool remove(const std::filesystem::path& source);//Deletes the given file

        //Write operations
        bool append(const std::filesystem::path& file, std::string_view data);//Appends data to the given file
        bool overwrite(const std::filesystem::path& file, std::string_view data);//Overwrites the file with the given data
        
        std::string getFileContents(const std::filesystem::path& file) const;

        const std::filesystem::path& root() const{

            return virtualRoot;
        }
        
        std::optional<std::vector<u8>> readBytes(const std::filesystem::path& file);
        std::string readString(const std::filesystem::path& file);

        private:

        bool safePath(const std::filesystem::path& path) const;//to avoid touching arbitrary files outside the game folder

        std::filesystem::path virtualRoot{};//root folder containing the game
    };
}