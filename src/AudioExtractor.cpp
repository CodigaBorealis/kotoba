#include "Kotoba/Systems/Audio/AudioExtractor.hpp"
#include "Kotoba/Components/AudioComponents.hpp"
#include "Kotoba/Systems/Audio/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/ResourceLoader.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
namespace Kotoba{
    /**
    - Scans entities in a scene and builds audio commands from their
    - audio source and playback/parameter components.
    - @param scene Pointer to the Scene to inspect for audio entities.
    - @return Vector of AudioCommand objects collected from entities with at
    - least one audio or playback component.
    */
    std::vector<AudioCommand> AudioExtractor::collectAudioCommands(Scene* scene){
        
        std::vector<AudioCommand> result{};

        scene->forEachEntity([&](Scene::Entity entity){

            AudioResource data{};

            if(auto* music = scene->get<MusicComponent>(entity)) data = resources.getMusic(music->resourceID);

            if(auto* sound = scene->get<SoundComponent>(entity)) data = resources.getSound(sound->resourceID);

            if(std::holds_alternative<std::monostate>(data)) return;

            auto make = [&](CommandType type){

                AudioCommand command{};
                command.type = type;
                command.data = data;
                return command;
            };

            if(auto* playback = scene->get<AudioPlaybackComponent>(entity)){

                if(playback->shouldPlay){

                    auto command = make(CommandType::Play);

                    command.looping = playback->looping;

                    result.push_back(std::move(command));

                    playback->shouldPlay = false;
                }
            }

            if(auto* volume = scene->get<AudioVolumeComponent>(entity)){

                auto command = make(CommandType::Volume);

                command.volume = volume->volume;

                result.push_back(std::move(command));
            }

            if(auto* pitch = scene->get<AudioPitchComponent>(entity)){

                auto command = make(CommandType::Pitch);

                command.pitch = pitch->pitch;

                result.push_back(std::move(command));
            }

            if(auto* pan = scene->get<AudioPanComponent>(entity)){

                auto command = make(CommandType::Pan);

                command.pan = pan->pan;

                result.push_back(std::move(command));
            }
        });

        return result;
    }

}