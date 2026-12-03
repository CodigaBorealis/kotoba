#include "Kotoba/Systems/Audio/AudioExtractor.hpp"
#include "Kotoba/Components/AudioComponents.hpp"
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

            bool hasAudio{false};

            AudioCommand command{};

            if(auto* music = scene->get<MusicComponent>(entity)){

                hasAudio = true;
                command.data = resources.getMusic(music->resourceID);
            }

            if(auto* sound = scene->get<SoundComponent>(entity)){

                hasAudio = true;
                command.data = resources.getSound(sound->resourceID);
            }

            if(auto* playback = scene->get<AudioPlaybackComponent>(entity)){

                hasAudio = true;
                command.looping = playback->looping;
                command.state = playback->state;
                command.play = playback->shouldPlay;
            }

            if(auto* volume = scene->get<AudioVolumeComponent>(entity)){

                hasAudio = true;
                command.volume = volume->volume;
            }

            if(auto* pitch = scene->get<AudioPitchComponent>(entity)){

                hasAudio = true;
                command.pitch = pitch->pitch;
            }


            if(auto* pan = scene->get<AudioPanComponent>(entity)){

                    hasAudio = true;
                    command.pan = pan->pan;
            }

            if(!hasAudio) return;

            result.push_back(std::move(command));
        });

        return result;

    }

}