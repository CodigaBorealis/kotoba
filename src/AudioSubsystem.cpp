#include "Kotoba/Systems/Audio/AudioSubsystem.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp"
#include "Kotoba/Components/AudioComponents.hpp"

namespace Kotoba{

    void AudioSubsystem::manageAudio(Scene* scene){

        if(!scene) return;
        
        auto audioCommands = extrctor.collectAudioCommands(scene); 

        plyer.submitBatch(audioCommands);
        plyer.execute();

        scene->forEachEntity([this, &scene](Scene::Entity entity){

                if(auto* playback = scene->get<AudioPlaybackComponent>(entity)){

                    if(playback->shouldPlay) playback->shouldPlay = false;
                }
            });
    }
}