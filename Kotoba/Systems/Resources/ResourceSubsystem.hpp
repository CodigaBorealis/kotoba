#pragma once
#include "Filesystem/NativeFilesystem.hpp"
#include "ResourceManager/ResourceLoader.hpp"
#include <utility>

namespace Kotoba{

    class ResourceSubsystem{

        public:

        explicit ResourceSubsystem(std::filesystem::path root)
            :
            fsystem(std::move(root)),
            rm(fsystem)
            {}

        NativeFilesystem& filesystem(){

            return fsystem;
        }

        ResourceManager& resources(){

            return rm;
        }

        private:

        NativeFilesystem fsystem;
        ResourceManager rm;
    };
}