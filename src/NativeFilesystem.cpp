#include "Kotoba/Systems/Resources/Filesystem/NativeFilesystem.hpp"
#include <filesystem>
#include <fstream>

namespace Kotoba{

    bool NativeFilesystem::safePath(const std::filesystem::path& path) const{

        if(path.empty()) return false;

        std::filesystem::path root{std::filesystem::weakly_canonical(virtualRoot)};
        
        std::filesystem::path target{std::filesystem::weakly_canonical(path.is_absolute() ? path : root / path)};

        auto rootIt{root.begin()};
        auto targetIt{target.begin()};

        for(; rootIt != root.end(); ++rootIt, ++targetIt){

            if(targetIt == target.end() || *rootIt != *targetIt) return false;
        }

        return true;
    }

    bool NativeFilesystem::exists(const std::filesystem::path& file) const{
        
        auto resolved{resolve(file)};

        return resolved && std::filesystem::exists(*resolved);
    }

    std::optional<std::filesystem::path> NativeFilesystem::resolve(const std::filesystem::path& file) const{

        if(!safePath(file)) return std::nullopt;

        auto root = std::filesystem::weakly_canonical(virtualRoot);

        auto resolved{std::filesystem::weakly_canonical(file.is_absolute() ? file : root / file)};

        return resolved;
    }

    bool NativeFilesystem::create(const std::filesystem::path& location, std::string_view contents){
        
        auto resolved{resolve(location)};

        if(!resolved || std::filesystem::exists(*resolved)) return false;

        std::filesystem::create_directory(resolved->parent_path());

        std::ofstream stream{*resolved, std::ios::binary};

        if(!stream) return false;

        stream.write(contents.data(), contents.size());

        return stream.good();
    }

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

    bool NativeFilesystem::remove(const std::filesystem::path& source){

        auto resolvedSource{resolve(source)};

        if(!resolvedSource || !std::filesystem::exists(*resolvedSource)) return false;

        if(*resolvedSource == std::filesystem::weakly_canonical(virtualRoot)) return false;

        return std::filesystem::remove(*resolvedSource);
    }

    bool NativeFilesystem::append(const std::filesystem::path& file, std::string_view data){

        auto resolved{resolve(file)};

        if(!resolved || !std::filesystem::exists(*resolved)) return false;

        std::ofstream stream{*resolved, std::ios::binary | std::ios::app};

        if(!stream) return false;

        stream.write(data.data(), data.size());

        return stream.good();
    }

    bool NativeFilesystem::overwrite(const std::filesystem::path& file, std::string_view data){

        auto resolved{resolve(file)};

        if(!resolved || !std::filesystem::exists(*resolved)) return false;

        std::ofstream stream{*resolved, std::ios::binary | std::ios::trunc};

        if(!stream) return false;

        stream.write(data.data(), data.size());

        return stream.good();

    }
    
}