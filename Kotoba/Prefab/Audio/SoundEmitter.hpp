#pragma once
#include "Kotoba/Components/AudioComponents.hpp"
#include "Kotoba/Systems/Audio/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include "Kotoba/Systems/Scene/Scene.hpp" 

namespace Kotoba{

    class SoundEmitter{
 
        public:
        
        ResourceID audio{};
        AudioPlaybackComponent playback{.state = PlaybackState::Stopped, .looping = false, .shouldPlay = false};
        f32 volume{1};
        f32 pitch{1};
        f32 pan{0};
        bool hasAudio{false};

        SoundEmitter() = default;

        SoundEmitter(ResourceID audio, bool shouldPlay = false, bool loop = false, f32 volume = 1, f32 pitch = 1, f32 pan = 0)
            :
            audio(audio),
            playback(shouldPlay ? PlaybackState::Playing : PlaybackState::Stopped, loop, shouldPlay),
            volume(volume),
            pitch(pitch),
            pan(pan),
            hasAudio(true)
            {}

        Scene::Entity spawn(Scene& scene){

            targetScene = &scene;
            self = scene.create();

            scene.add<AudioPlaybackComponent>(self, playback);
            scene.add<AudioVolumeComponent>(self, volume);
            scene.add<AudioPitchComponent>(self, pitch);
            scene.add<AudioPanComponent>(self, pan);

            if(hasAudio) scene.add<SoundComponent>(self, audio);
            
            return self;
        }

        template <ComponentType T>

        T* getComponent(){
            
            if(!targetScene || !targetScene->valid(self)) return nullptr;
            
            return targetScene->get<T>(self);
        }

        Scene::Entity entity() const noexcept{

             return self; 
        }

        operator Scene::Entity() const noexcept{

             return self; 
        }

        private:
        
        Scene* targetScene{nullptr};
        Scene::Entity self{};
    };
}