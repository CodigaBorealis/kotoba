#pragma once
#include <filesystem>
#include "Kotoba/Systems/Scene/Serialization/EntityDeserializer.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "EntitySerializer.hpp"

namespace Kotoba{

    class Scene;
    class NativeFilesystem;

    class SceneSerializer{

        public:

        SceneSerializer(NativeFilesystem& filesystem);
        
        void serializeScene(Scene& scene, const std::filesystem::path outputFolder, const std::string& name) const;

        Scene deserialize(const std::filesystem::path& file) const;

        private:

        EntitySerializer serializer{};
        EntityDeserializer deserializer{};
        NativeFilesystem& filesystem;
    };

}