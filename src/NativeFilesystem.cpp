#include "Kotoba/Systems/Resources/Filesystem/NativeFilesystem.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Resources/Filesystem/ByteReader.hpp"
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <optional>
#include <vector>
#include <utility>

namespace Kotoba{

    std::optional<std::ifstream> NativeFilesystem::openFile(const std::filesystem::path& filePath) const{

        std::ifstream file{filePath};
        
        if(!file.is_open()) return std::nullopt;

        return std::optional<std::ifstream>{std::move(file)};
    }

    /**
    - Checks whether a path resolves inside the virtual root directory.
    - @param path File or directory path to validate.
    - @return True if the resolved path stays within virtualRoot, false
    - otherwise.
    */
    bool NativeFilesystem::safePath(const std::filesystem::path& path) const{

        if(path.empty()) return false;

        std::filesystem::path root = std::filesystem::weakly_canonical(virtualRoot);
        
        std::filesystem::path target = std::filesystem::weakly_canonical(path.is_absolute() ? path : root / path);

        if(root == target) return true;

        std::string rootString = root.string();

        if(!rootString.empty() && rootString.back() != std::filesystem::path::preferred_separator)  rootString.push_back(std::filesystem::path::preferred_separator);

        const std::string targetString = target.string();

        return targetString.size() > rootString.size() && targetString.compare(0, rootString.size(), rootString) == 0;
    }
    /**
    - Checks whether a valid path within the virtual root exists on disk.
    - @param file Path to check for existence.
    - @return True if the path is safe and exists, false otherwise.
    */
    bool NativeFilesystem::exists(const std::filesystem::path& file) const{
        
        auto resolved{resolve(file)};

        return resolved && std::filesystem::exists(*resolved);
    }
    /**
    - Resolves a path against the virtual root if it passes path safety
    - checks.
    - @param file Relative or absolute path to resolve.
    - @return Canonicalized path inside virtualRoot, or std::nullopt if
    - unsafe.
    */
    std::optional<std::filesystem::path> NativeFilesystem::resolve(const std::filesystem::path& file) const{

        if(!safePath(file)) return std::nullopt;

        auto root = std::filesystem::weakly_canonical(virtualRoot);

        auto resolved{std::filesystem::weakly_canonical(file.is_absolute() ? file : root / file)};

        return resolved;
    }   
    /**
    - Creates a new file inside the virtual root and writes initial
    - contents to it.
    - @param location Target file path relative to or inside virtualRoot.
    - @param contents Initial data written to the file.
    - @return True if the file was created and written successfully, false
    - otherwise.
    - @note Fails if the path is unsafe or the target already exists.
    */
    bool NativeFilesystem::create(const std::filesystem::path& location, std::string_view contents){
        
        auto resolved{resolve(location)};

        if(!resolved || std::filesystem::exists(*resolved)) return false;

        std::filesystem::create_directories(resolved->parent_path());

        std::ofstream stream{*resolved, std::ios::binary};

        if(!stream) return false;

        stream.write(contents.data(), contents.size());

        return stream.good();
    }
    /**
    - Copies a regular file within the virtual root into a destination
    - directory within the virtual root.
    - @param source Path to the source file.
    - @param destinationDirectory Path to the target directory.
    - @return True if copied successfully, false otherwise.
    */
    bool NativeFilesystem::copy(const std::filesystem::path& source, const std::filesystem::path& destinationDirectory){

        auto resolvedSource{resolve(source)};
        auto resolvedDestination{resolve(destinationDirectory)};

        if(!resolvedSource || !resolvedDestination) return false;

        if(!std::filesystem::is_regular_file(*resolvedSource)) return false;

        if(!std::filesystem::is_directory(*resolvedDestination)) return false;

        auto target{*resolvedDestination / resolvedSource->filename()};

        if(std::filesystem::exists(target)) return false;

        return std::filesystem::copy_file(*resolvedSource, target);
    }
    /**
    - Moves a regular file within the virtual root to a destination
    - directory within the virtual root.
    - @param source Path to the source file.
    - @param destinationDirectory Path to the target directory.
    - @return True if moved successfully, false otherwise.
    */
    bool NativeFilesystem::move(const std::filesystem::path& source, const std::filesystem::path& destinationDirectory){

        auto resolvedSource{resolve(source)};
        auto resolvedDestination{resolve(destinationDirectory)};

        if(!resolvedSource || !resolvedDestination) return false;

        if(!std::filesystem::is_regular_file(*resolvedSource)) return false;

        if(!std::filesystem::is_directory(*resolvedDestination)) return false;

        auto target{*resolvedDestination / resolvedSource->filename()};

        if(std::filesystem::exists(target) || *resolvedSource == target) return false;

        std::filesystem::rename(*resolvedSource, target);

        return true;
    }
    /**
    - Removes a file or empty entry inside the virtual root.
    - @param source Path to the target entry to remove.
    - @return True if removed successfully, false otherwise.
    - @note Refuses to remove the virtual root directory itself.
    */
    bool NativeFilesystem::remove(const std::filesystem::path& source){

        auto resolvedSource{resolve(source)};

        if(!resolvedSource || !std::filesystem::exists(*resolvedSource)) return false;

        if(*resolvedSource == std::filesystem::weakly_canonical(virtualRoot)) return false;

        return std::filesystem::remove(*resolvedSource);
    }
    /**
    - Appends data to an existing file inside the virtual root.
    - @param file Path to the existing target file.
    - @param data Bytes to append to the end of the file.
    - @return True if appended successfully, false otherwise.
    */
    bool NativeFilesystem::append(const std::filesystem::path& file, std::string_view data){

        auto resolved{resolve(file)};

        if(!resolved || !std::filesystem::exists(*resolved)) return false;

        std::ofstream stream{*resolved, std::ios::binary | std::ios::app};

        if(!stream) return false;

        stream.write(data.data(), data.size());

        return stream.good();
    }
    /**
    - Overwrites the contents of an existing file inside the virtual root.
    - @param file Path to the existing target file.
    - @param data New data to write into the file.
    - @return True if overwritten successfully, false otherwise.
    */
    bool NativeFilesystem::overwrite(const std::filesystem::path& file, std::string_view data){

        auto resolved{resolve(file)};

        if(!resolved || !std::filesystem::exists(*resolved)) return false;

        std::ofstream stream{*resolved, std::ios::binary | std::ios::trunc};

        if(!stream) return false;

        stream.write(data.data(), data.size());

        return stream.good();

    }
    /**
    - Loads a file contents onto memory
    - @param file Path to the target file
    - @return A string containing the data inside the file
    - @throws IOException if the file is not found or cannot be opened
    - @note should be avoided on large files
    */
    std::string NativeFilesystem::getFileContents(const std::filesystem::path& file) const{

        auto resolved{resolve(file)};

        if(!resolved || !std::filesystem::exists(*resolved)) throw Kotoba::IOException("File not found: " + file.string(), ErrorCode::FileNotFound);

        std::ifstream stream{*resolved, std::ios::binary};
    
        if(!stream.is_open()) throw Kotoba::IOException("Failed to open a file: " + resolved->string(), ErrorCode::FilesystemError);

        return std::string{ std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
    }
    /**
    - Loads the raw bytes of a file into memory
    - @param file Path to the target file
    - @return a vector containing the bytes of the file on sucess or a std::nullopt on fail
    - @note loads the entire file into memory when extracting the contents
    */
    std::optional<std::vector<u8>> NativeFilesystem::readBytes(const std::filesystem::path& file){

        std::string data = getFileContents(file);

        if(data.empty()) return std::nullopt;

        std::vector<u8> bytes(data.size());

        std::memcpy(bytes.data(), data.data(), data.size());

        return bytes;
    }
    /**
    - Reads a 32-bit length-prefixed string from a file
    - @param file Path to the target file
    - @return a string containing the data
    - @throw IOException if the string cannot be read
    - @note loads the entire file into memory when extracting the contents
    */
    std::string NativeFilesystem::readString(const std::filesystem::path& file){

        const std::string raw = getFileContents(file);

        ByteReader reader{std::span<const u8>{reinterpret_cast<const u8*>(raw.data()),raw.size()},0};

        std::string decoded{};

        if(!reader.readString(decoded)) throw Kotoba::IOException("Failed to read length-prefixed string from file: " + file.string(), ErrorCode::FilesystemError);

        return decoded;
    }

    
}