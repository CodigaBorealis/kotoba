#include "Kotoba/Components/Components.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Systems/Scene/Serialization/SceneSerializer.hpp"
#include "Kotoba/Systems/Resources/Filesystem/NativeFilesystem.hpp"
#include "Kotoba/Utils/StringUtils.hpp"

namespace Kotoba{

    SceneSerializer::SceneSerializer(NativeFilesystem& filesystem)
        :
        filesystem(filesystem)
        {

            serializer.registerComponent<TransformComponent>("Transform");
            serializer.registerComponent<ColorComponent>("Color");
            serializer.registerComponent<GeometryComponent>("Geometry");
            serializer.registerComponent<TextureComponent>("Texture");
            serializer.registerComponent<TextComponent>("Text");
            serializer.registerComponent<RenderStyleComponent>("RenderStyle");
            serializer.registerComponent<LayerComponent>("Layer");
            serializer.registerComponent<MusicComponent>("Music");
            serializer.registerComponent<SoundComponent>("Sound");
            serializer.registerComponent<AudioPlaybackComponent>("AudioPlayback");
            serializer.registerComponent<AudioVolumeComponent>("AudioVolume");
            serializer.registerComponent<AudioPitchComponent>("AudioPitch");
            serializer.registerComponent<AudioPanComponent>("AudioPan");
            serializer.registerComponent<InputComponent>("Input");
            serializer.registerComponent<PointerTargetComponent>("PointerTarget");
            serializer.registerComponent<PointerModifierComponent>("PointerModifier");
            serializer.registerComponent<StateComponent>("State");
            serializer.registerComponent<DialogueComponent>("Dialogue");
            serializer.registerComponent<LayoutComponent>("Layout");
            serializer.registerComponent<VerticalLayoutComponent>("VerticalLayout");
            serializer.registerComponent<HorizontalLayoutComponent>("HorizontalLayout");
            serializer.registerComponent<GridLayoutComponent>("GridLayout");
        }

    void SceneSerializer::serializeScene(Scene& scene, const std::filesystem::path outputFolder, const std::string& name) const{

        nlohmann::json sceneJson = serializer.serialize(scene);

        std::filesystem::path filename = outputFolder / (name + ".json");

        filesystem.create(filename, sceneJson.dump(2));
    }

    Scene SceneSerializer::deserialize(const std::filesystem::path& file) const{
        
        auto resolved = filesystem.resolve(file);
        
        if(!resolved || !filesystem.exists(*resolved)) throw Kotoba::IOException("File not found : " + file.string(), ErrorCode::FileNotFound);

        if(Utils::toUpper(resolved->extension()) != ".JSON") throw Kotoba::IOException("File not a json file : " + resolved->string(), ErrorCode::FileInvalidFormat);

        auto fileStream = filesystem.openFile(*resolved);

        if(!fileStream) throw Kotoba::IOException("File could not be opened: " + resolved->string(), ErrorCode::FilesystemError);
        
        auto parsed = nlohmann::json::parse(*fileStream);

        return deserializer.deserialize(parsed);
    }


}