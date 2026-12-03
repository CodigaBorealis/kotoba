#pragma once
#include "Kotoba/Systems/Audio/AudioExtractor.hpp"
#include "Kotoba/Systems/Audio/AudioPlayer.hpp"

namespace Kotoba{

    class ResourceManager;
    class AudioSubsystem{

        public:

        explicit AudioSubsystem(ResourceManager& resources)
            :
            extrctor(resources)
            {}

        void manageAudio(Scene& scene);

        AudioPlayer& player(){

            return plyer;
        }
        
        private:

        AudioPlayer plyer;
        AudioExtractor extrctor;
    };
}