#include "Kotoba/Systems/Resources/ResourceManager/ResourceLoader.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Resources/Filesystem/NativeFilesystem.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <set>
#include <utility>
#include <variant>
#include <type_traits>

namespace Kotoba{
    
    struct ResourceManager::Impl{
        
        Impl(NativeFilesystem& filesystem)
            :
            filesystem(filesystem)
            {}

        using Resource = std::variant<std::shared_ptr<Image>, std::shared_ptr<Texture>, std::shared_ptr<Font>, std::shared_ptr<Music>, std::shared_ptr<Sound>>;

        //This implementation may cause memory leaks on the long run if the scenes referencing the resources arent properly destroyed
        /**
        - Retrieves a typed shared pointer to a loaded resource by ID.
        - @tparam T Expected resource type stored in the Resource variant.
        - @param id Identifier of the resource to retrieve.
        - @return Shared pointer to T if found, or nullptr if id is not present.
        - @throws ResourceException If id exists but holds a different resource type.
        */
        template<typename T>
                
        std::shared_ptr<T> get(ResourceID id) const{

            auto it = resources.find(id);

            if(it == resources.end()) return nullptr;

            if(auto* resource = std::get_if<std::shared_ptr<T>>(&it->second)) return *resource;
                    
            throw ResourceException("This id belongs to a resource of a different type: " + std::to_string(id), ErrorCode::ResourceBadRequest);
        }
        /**
        - Resolves a file path inside the project root, constructs a resource
        - of type T, registers it under a new ResourceID, and records the file.
        - @tparam T Resource type to instantiate from the resolved path.
        - @param file Path to the resource file.
        - @return Newly assigned ResourceID for the loaded resource.
        - @throws ResourceException If the path is outside the project root or
        - the file has already been loaded for type T.
        */
        template<typename T>

        ResourceID loadResource(const std::filesystem::path& file){

            auto normalized = filesystem.resolve(file);

            if(!normalized) throw Kotoba::ResourceException("Resource not found inside the root of the project " + (filesystem.root() / file).string(), ErrorCode::ResourceNotFound);

            auto resolvedString{normalized->string()};

            auto key = std::make_pair(resolvedString, std::type_index(typeid(T)));

            if(seenFiles.contains(key)) throw ResourceException("This file has already been loaded: " + resolvedString, ErrorCode::ResourceDuplicatedResource);

            auto resource = std::make_shared<T>(std::filesystem::path{resolvedString});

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
    /**
    - Loads an Image resource from the specified file path.
    - @param file Path to the image file.
    - @return ResourceID assigned to the loaded Image.
    - @throws ResourceException If the path is invalid or already loaded.
    */
    ResourceID ResourceManager::loadImage(const std::filesystem::path& file){

        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Image>(file);
    }
    /**
    - Loads a Texture resource from the specified file path.
    - @param file Path to the texture file.
    - @return ResourceID assigned to the loaded Texture.
    - @throws ResourceException If the path is invalid or already loaded.
    */
    ResourceID ResourceManager::loadTexture(const std::filesystem::path& file){

        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Texture>(file);

    }
    /**
    - Loads a Font resource from the specified file path.
    - @param file Path to the font file.
    - @return ResourceID assigned to the loaded Font.
    - @throws ResourceException If the path is invalid or already loaded.
    */
    ResourceID ResourceManager::loadFont(const std::filesystem::path& file){
        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Font>(file);

    }
    /**
    - Loads a Music resource from the specified file path.
    - @param file Path to the music file.
    - @return ResourceID assigned to the loaded Music stream.
    - @throws ResourceException If the path is invalid or already loaded.
    */
    ResourceID ResourceManager::loadMusic(const std::filesystem::path& file){
        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Music>(file);

    }
    /**
    - Loads a Sound resource from the specified file path.
    - @param file Path to the sound file.
    - @return ResourceID assigned to the loaded Sound.
    - @throws ResourceException If the path is invalid or already loaded.
    */
    ResourceID ResourceManager::loadSound(const std::filesystem::path& file){
        //Someone else manages actually veryfing that the paths are valid
        //Assume they are

        return impl->loadResource<Sound>(file);

    }
    /**
    - Retrieves a loaded Image by its ResourceID.
    - @param id Identifier of the Image resource.
    - @return Shared pointer to the Image, or nullptr if not found.
    - @throws ResourceException If id belongs to a different resource type.
    */
    std::shared_ptr<Image> ResourceManager::getImage(ResourceID id) const{

        return impl->get<Image>(id);
    }
    /**
    - Retrieves a loaded Texture by its ResourceID.
    - @param id Identifier of the Texture resource.
    - @return Shared pointer to the Texture, or nullptr if not found.
    - @throws ResourceException If id belongs to a different resource type.
    */
    std::shared_ptr<Texture> ResourceManager::getTexture(ResourceID id) const{

        return impl->get<Texture>(id);
    }
    /**
    - Retrieves a loaded Font by its ResourceID.
    - @param id Identifier of the Font resource.
    - @return Shared pointer to the Font, or nullptr if not found.
    - @throws ResourceException If id belongs to a different resource type.
    */
    std::shared_ptr<Font> ResourceManager::getFont(ResourceID id) const{

        return impl->get<Font>(id);
    }
    /**
    - Retrieves a loaded Music stream by its ResourceID.
    - @param id Identifier of the Music resource.
    - @return Shared pointer to the Music stream, or nullptr if not found.
    - @throws ResourceException If id belongs to a different resource type.
    */
    std::shared_ptr<Music> ResourceManager::getMusic(ResourceID id) const{

        return impl->get<Music>(id);
    }
    /**
    - Retrieves a loaded Sound by its ResourceID.
    - @param id Identifier of the Sound resource.
    - @return Shared pointer to the Sound, or nullptr if not found.
    - @throws ResourceException If id belongs to a different resource type.
    */
    std::shared_ptr<Sound> ResourceManager::getSound(ResourceID id) const{

        return impl->get<Sound>(id);
    }
    /**
    - Unloads a resource by ID and allows its source file to be loaded
    - again for that type.
    - @param id Identifier of the resource to unload.
    - @return True if the resource existed and was removed, false otherwise.
    */
    bool ResourceManager::unload(ResourceID id){

        auto it = impl->resources.find(id);

        if(it == impl->resources.end()) return false;
        
        auto seenKey = std::visit([](const auto& resource){

            using T = typename std::decay_t<decltype(*resource)>;

            return std::make_pair(resource->source().string(), std::type_index(typeid(T)));

        }, it->second);

        impl->seenFiles.erase(seenKey);

        impl->resources.erase(it);

        return true;
    }
    /**
    - Checks whether a resource with the given ID is currently loaded.
    - @param id Identifier of the resource to check.
    - @return True if present in the manager, false otherwise.
    */
    bool ResourceManager::contains(ResourceID id){

        return impl->resources.contains(id);

    }
}