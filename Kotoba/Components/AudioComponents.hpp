#pragma once
#include "Kotoba/Core/Concepts.hpp"
#include "Kotoba/Systems/Audio/Types.hpp"
#include "Kotoba/Systems/Resources/ResourceManager/Types.hpp"
#include <nlohmann/json.hpp>

namespace Kotoba{


    /*
    *Represents a component that can have a Music resource
    */

    struct MusicComponent{
            
        ResourceID resourceID{0};
    };   
    
    /*
    *Represents a component that can have a Sound resource
    */

    struct SoundComponent{

        ResourceID resourceID{0};
    };

    /*
    *Represents a component that can play audio
    */

    struct AudioPlaybackComponent{

        PlaybackState state{PlaybackState::Stopped};
        bool looping{false};
        bool shouldPlay{true};

    };  

    /*
    *Represents a component that can control the volume of an audio component
    */

    struct AudioVolumeComponent{

        f32 volume{1};
    };
    /*
    *Represents a component that can control the pitch of an audio component
    */

    struct AudioPitchComponent{

        f32 pitch{1};
    };

    /*
    *Represents a component that can loop an audio component
    */

    /*
    *Represents a component that can control the paning of an audio component
    */

    struct AudioPanComponent{

        f32 pan{0};
    };
    template<> inline constexpr bool IsComponent<MusicComponent> = true;
    template<> inline constexpr bool IsComponent<SoundComponent> = true;
    template<> inline constexpr bool IsComponent<AudioPlaybackComponent> = true;
    template<> inline constexpr bool IsComponent<AudioVolumeComponent> = true;
    template<> inline constexpr bool IsComponent<AudioPitchComponent> = true;
    template<> inline constexpr bool IsComponent<AudioPanComponent> = true;
   
}

namespace nlohmann {

    // 1. MusicComponent
    template<>

    struct adl_serializer<Kotoba::MusicComponent>{

        static void to_json(json& j, const Kotoba::MusicComponent& component){

            j = json{{"resourceID", component.resourceID}};
        }

        static void from_json(const json& j, Kotoba::MusicComponent& component){

            if (j.contains("resourceID")) j.at("resourceID").get_to(component.resourceID);
        }
    };

    template<>

    struct adl_serializer<Kotoba::SoundComponent>{

        static void to_json(json& j, const Kotoba::SoundComponent& component){

            j = json{{"resourceID", component.resourceID}};
        }

        static void from_json(const json& j, Kotoba::SoundComponent& component){

            if (j.contains("resourceID")) j.at("resourceID").get_to(component.resourceID);
        }
    };

    template<>

    struct adl_serializer<Kotoba::PlaybackState>{

        using PlaybackState = Kotoba::PlaybackState;

        static void to_json(json& j, const PlaybackState& state){

            switch(state){

                case PlaybackState::Playing: j = "Playing"; break;
                case PlaybackState::Paused: j = "Paused";  break;
                default: j = "Stopped"; break;
            }
        }

        static void from_json(const json& j, PlaybackState& state){

            if (j.is_string()){

                const auto val = j.get<std::string>();

                if(val == "Playing"){

                    state = PlaybackState::Playing;

                }else if(val == "Paused"){

                    state = PlaybackState::Paused;

                }else{

                    state = PlaybackState::Stopped;
                }

            }else if (j.is_number_integer()){

                state = static_cast<PlaybackState>(j.get<int>());
            }
        }
    };

    template<>

    struct adl_serializer<Kotoba::AudioPlaybackComponent>{

        static void to_json(json& j, const Kotoba::AudioPlaybackComponent& component){

            j = json{
                {"state", component.state},
                {"looping", component.looping},
                {"shouldPlay", component.shouldPlay}
            };
        }

        static void from_json(const json& j, Kotoba::AudioPlaybackComponent& component){

            if (j.contains("state")) j.at("state").get_to(component.state);
            if (j.contains("looping")) j.at("looping").get_to(component.looping);
            if (j.contains("shouldPlay")) j.at("shouldPlay").get_to(component.shouldPlay);
        }
    };

    template<>

    struct adl_serializer<Kotoba::AudioVolumeComponent>{

        static void to_json(json& j, const Kotoba::AudioVolumeComponent& component){

            j = json{{"volume", component.volume}};
        }

        static void from_json(const json& j, Kotoba::AudioVolumeComponent& component){

            if (j.contains("volume")) j.at("volume").get_to(component.volume);
        }
    };

    template<>

    struct adl_serializer<Kotoba::AudioPitchComponent>{

        static void to_json(json& j, const Kotoba::AudioPitchComponent& component){

            j = json{{"pitch", component.pitch}};
        }

        static void from_json(const json& j, Kotoba::AudioPitchComponent& component){

            if (j.contains("pitch")) j.at("pitch").get_to(component.pitch);
        }
    };

    template<>

    struct adl_serializer<Kotoba::AudioPanComponent>{

        static void to_json(json& j, const Kotoba::AudioPanComponent& component){

            j = json{{"pan", component.pan}};
        }

        static void from_json(const json& j, Kotoba::AudioPanComponent& component){
            
            if (j.contains("pan")) j.at("pan").get_to(component.pan);
        }
    };
}