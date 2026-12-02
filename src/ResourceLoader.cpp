#include "Kotoba/Resources/ResourceManager/ResourceLoader.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Resources/Filesystem/NativeFilesystem.hpp"
#include <memory>
#include <stdexcept>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <set>
#include <utility>
#include <variant>
namespace Kotoba{
    
    struct ResourceManager::Impl{
        
        Impl(NativeFilesystem& filesystem)
            :
            filesystem(filesystem)
            {}

        using Resource = std::variant<std::unique_ptr<Image>, std::unique_ptr<Texture>, std::unique_ptr<Font>, std::unique_ptr<Music>, std::unique_ptr<Sound>>;

        template<typename T>
                
        T* get(ResourceID id) const{

            auto it = resources.find(id);

            if(it == resources.end()) return nullptr;

            if(auto* resource = std::get_if<std::unique_ptr<T>>(&it->second)) return resource->get();
                    
            throw ResourceException("This id belongs to a resource of a different type: " + std::to_string(id), ErrorCode::ResourceBadRequest);
        }

        template<typename T>

        ResourceID loadResource(const std::filesystem::path& file){

            auto normalized = filesystem.resolve(file);

            if(!normalized) throw Kotoba::ResourceException("Resource not found inside the root of the project " + (filesystem.root() / file).string(), ErrorCode::ResourceNotFound);

            auto resolvedString{normalized->string()};

            auto key = std::make_pair(resolvedString, std::type_index(typeid(T)));

            if(seenFiles.contains(key)) throw ResourceException("This file has already been loaded: " + resolvedString, ErrorCode::ResourceDuplicatedResource);

            auto resource = std::make_unique<T>(resolvedString.c_str());

            ResourceID id = ++lastID;

            resources.emplace(id, std::move(resource));
            seenFiles.emplace(std::move(key));

            return lastID;  
        }

        NativeFilesystem& filesystem;
        std::set<std::pair<std::string, std::type_index>> seenFiles{};
        std::unordered_map<ResourceID, Resource> resources{};

        ResourceID lastID{0};
    };

    ResourceManager::ResourceManager(NativeFilesystem& filesystem)
        :
        impl(std::make_unique<Impl>(filesystem))
        {}

    ResourceManager::~ResourceManager() = default;   
    
    ResourceID ResourceManager::loadImage(const std::filesystem::path& file){

        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Image>(file);
    }

    ResourceID ResourceManager::loadTexture(const std::filesystem::path& file){

        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Texture>(file);

    }

    ResourceID ResourceManager::loadFont(const std::filesystem::path& file){
        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Font>(file);

    }

    ResourceID ResourceManager::loadMusic(const std::filesystem::path& file){
        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Music>(file);

    }

    ResourceID ResourceManager::loadSound(const std::filesystem::path& file){
        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Sound>(file);

    }

    Image* ResourceManager::getImage(ResourceID id) const{

        return impl->get<Image>(id);
    }

    Texture* ResourceManager::getTexture(ResourceID id) const{

        return impl->get<Texture>(id);
    }

    Font* ResourceManager::getFont(ResourceID id) const{

        return impl->get<Font>(id);
    }

    Music* ResourceManager::getMusic(ResourceID id) const{

        return impl->get<Music>(id);
    }

    Sound* ResourceManager::getSound(ResourceID id) const{

        return impl->get<Sound>(id);
    }
}