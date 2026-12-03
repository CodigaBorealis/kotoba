#include "Kotoba/Systems/Audio/AudioPlayer.hpp"
#include "Kotoba/Systems/Audio/Types.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Raylib.hpp"
#include "Kotoba/Core/Exception.hpp"
#include <iterator>
#include <memory>
#include <raylib.h>
#include <vector>
#include <type_traits>

namespace Kotoba{

    struct AudioPlayer::Impl{

        std::vector<std::shared_ptr<Music>> activeMusicStreams{};
        std::vector<AudioCommand> queuedCommands{};
    };

    AudioPlayer::AudioPlayer()
        :
        impl(std::make_unique<Impl>())
        {

        ::InitAudioDevice();
        
        }
    
    AudioPlayer::~AudioPlayer(){

        if(::IsAudioDeviceReady()){

            ::CloseAudioDevice();
        }
    }

    namespace{
        /**
        - Starts streaming a music resource if it is valid and not already
        - in the active stream list.
        - @param music Shared pointer to the Music resource.
        - @param command Audio command containing playback options such as looping.
        - @param activeStreams List of currently active music streams.
        - @throws AudioException If music is null or invalid.
        */
        void play(std::shared_ptr<Music> music, const AudioCommand& command, std::vector<std::shared_ptr<Music>>& activeStreams){

            if(!music || !music->isValid()) throw AudioException("Cannot play music resource", ErrorCode::NullPointerException);

            auto it = std::find(activeStreams.begin(), activeStreams.end(), music);;

            if(it != activeStreams.end()) return;

            music->native().looping = command.looping;

            ::PlayMusicStream(music->native());

            activeStreams.push_back(music);
            
        }
        /**
        - Plays a valid sound resource immediately.
        - @param sound Shared pointer to the Sound resource.
        - @param command Audio command associated with the playback request.
        - @throws AudioException If sound is null or invalid.
        */
        void play(std::shared_ptr<Sound> sound, const AudioCommand& command){

            if(!sound || !sound->isValid()) throw AudioException("Cannot play sound resource", ErrorCode::NullPointerException);
            
            ::PlaySound(sound->native());            
        }
        /**
        - Stops a music stream and removes it from the active stream list.
        - @param music Shared pointer to the Music resource.
        - @param command Audio command associated with the stop request.
        - @param activeStreams List of currently active music streams.
        - @throws AudioException If music is null or invalid.
        */
        void stop(std::shared_ptr<Music> music, const AudioCommand& command, std::vector<std::shared_ptr<Music>>& activeStreams){

            if(!music || !music->isValid()) throw AudioException("Cannot stop music resource", ErrorCode::NullPointerException);

            ::StopMusicStream(music->native());

            std::erase(activeStreams, music);
        }
        /**
        - Stops a sound resource if it is valid.
        - @param sound Shared pointer to the Sound resource.
        - @param command Audio command associated with the stop request.
        - @throws AudioException If sound is null or invalid.
        */
        void stop(std::shared_ptr<Sound> sound, const AudioCommand& command){

            if(!sound) throw AudioException("Cannot stop sound resource", ErrorCode::NullPointerException);

            if(!sound->isValid()) throw AudioException("Cannot stop sound resource", ErrorCode::NullPointerException);

            ::StopSound(sound->native());
            
        }
        /**
        - Sets the volume of a music stream.
        - @param music Shared pointer to the Music resource.
        - @param command Audio command containing the target volume.
        - @throws AudioException If music is null or invalid.
        */
        void volume(std::shared_ptr<Music> music, const AudioCommand& command){

            if(!music) throw AudioException("Cannot set the volume of a music resource", ErrorCode::NullPointerException);

            if(!music->isValid()) throw AudioException("Cannot set the volume of a music resource", ErrorCode::NullPointerException);

            ::SetMusicVolume(music->native(), command.volume);  
        }
        /**
        - Sets the volume of a sound resource.
        - @param sound Shared pointer to the Sound resource.
        - @param command Audio command containing the target volume.
        - @throws AudioException If sound is null or invalid.
        */
        void volume(std::shared_ptr<Sound> sound, const AudioCommand& command){

            if(!sound) throw AudioException("Cannot set the volume of a sound resource", ErrorCode::NullPointerException);

            if(!sound->isValid()) throw AudioException("Cannot set the volume of a sound resource", ErrorCode::NullPointerException);

            ::SetSoundVolume(sound->native(), command.volume);          
        }
        /**
        - Sets the pitch of a music stream.
        - @param music Shared pointer to the Music resource.
        - @param command Audio command containing the target pitch.
        - @throws AudioException If music is null or invalid.
        */
        void pitch(std::shared_ptr<Music>music, const AudioCommand& command){

            if(!music) throw AudioException("Cannot set the pitch of a music resource", ErrorCode::NullPointerException);

            if(!music->isValid()) throw AudioException("Cannot set the pitch of a music resource", ErrorCode::NullPointerException);

            ::SetMusicPitch(music->native(), command.pitch);  
        }
        /**
        - Sets the pitch of a sound resource.
        - @param sound Shared pointer to the Sound resource.
        - @param command Audio command containing the target pitch.
        - @throws AudioException If sound is null or invalid.
        */
        void pitch(std::shared_ptr<Sound> sound, const AudioCommand& command){

            if(!sound) throw AudioException("Cannot set the pitch of a sound resource", ErrorCode::NullPointerException);

            if(!sound->isValid()) throw AudioException("Cannot set the pitch of a sound resource", ErrorCode::NullPointerException);

            ::SetSoundPitch(sound->native(), command.pitch);           
        }
        /**
        - Sets the stereo pan of a music stream.
        - @param music Shared pointer to the Music resource.
        - @param command Audio command containing the target pan value.
        - @throws AudioException If music is null or invalid.
        */
        void pan(std::shared_ptr<Music> music, const AudioCommand& command){

            if(!music) throw AudioException("Cannot set the pan of a music resource", ErrorCode::NullPointerException);

            if(!music->isValid()) throw AudioException("Cannot set the pan of a music resource", ErrorCode::NullPointerException);

            ::SetMusicPan(music->native(), command.pan);   

        }
        /**
        - Sets the stereo pan of a sound resource.
        - @param sound Shared pointer to the Sound resource.
        - @param command Audio command containing the target pan value.
        - @throws AudioException If sound is null or invalid.
        */
        void pan(std::shared_ptr<Sound> sound, const AudioCommand& command){

            if(!sound) throw AudioException("Cannot set the pan of a sound resource", ErrorCode::NullPointerException);

            if(!sound->isValid()) throw AudioException("Cannot set the pan of a sound resource", ErrorCode::NullPointerException);

            ::SetSoundPan(sound->native(), command.pan);   
            
        }
        /**
        - Dispatches an AudioCommand targeting a Sound resource to the
        - corresponding playback or parameter function.
        - @param sound Shared pointer to the target Sound resource.
        - @param command Audio command to execute.
        */
        void executeCommand(std::shared_ptr<Sound> sound, const AudioCommand& command){
            //Sounds do not work for some reason
            switch(command.type){

                case CommandType::Play:

                    play(sound, command);
                    break;
                
                case CommandType::Stop:

                    stop(sound, command);
                    break;
                
                case CommandType::Volume:

                    volume(sound, command);
                    break;

                case CommandType::Pitch:

                    pitch(sound, command);
                    break;

                case CommandType::Pan:

                    pan(sound, command);
                    break;
            }
        }
        /**
        - Dispatches an AudioCommand targeting a Music stream to the
        - corresponding playback or parameter function.
        - @param music Shared pointer to the target Music resource.
        - @param command Audio command to execute.
        - @param activeStreams List of currently active music streams.
        */
        void executeCommand(std::shared_ptr<Music> music, const AudioCommand& command, std::vector<std::shared_ptr<Music>>& activeStreams){

            switch(command.type){

                case CommandType::Play:

                    play(music, command, activeStreams);
                    break;
                
                case CommandType::Stop:

                    stop(music, command, activeStreams);
                    break;
                
                case CommandType::Volume:

                    volume(music, command);
                    break;

                case CommandType::Pitch:

                    pitch(music, command);
                    break;

                case CommandType::Pan:

                    pan(music, command);
                    break;
            }
        }
    }
    /**
    - Enqueues a single audio command for later execution.
    - @param command AudioCommand to append to the queue.
    */
    void AudioPlayer::submit(AudioCommand command){

        impl->queuedCommands.push_back(std::move(command));
    }
    /**
    - Enqueues multiple audio commands for later execution.
    - @param commands Vector of AudioCommand objects to move into the queue.
    */
    void AudioPlayer::submitBatch(std::vector<AudioCommand> commands){

        impl->queuedCommands.reserve(commands.size() + impl->queuedCommands.size());

        std::move(commands.begin(), commands.end(), std::back_inserter(impl->queuedCommands));
    }
    /**
    - Executes all queued audio commands, clears the queue, and updates
    - active music streams, removing finished or invalid streams.
    */

    void AudioPlayer::execute(){
        
        for(const auto& command : impl->queuedCommands){

            std::visit([&command, this](const auto& audio){

                using T = std::decay_t<decltype(audio)>;

                if constexpr(std::is_same_v<T, std::shared_ptr<Sound>>){

                    executeCommand(audio, command);
                    
                }else if constexpr(std::is_same_v<T, std::shared_ptr<Music>>){

                    executeCommand(audio, command, impl->activeMusicStreams);
                }

            }, command.data);
        }

        impl->queuedCommands.clear();

        for(auto it = impl->activeMusicStreams.begin(); it != impl->activeMusicStreams.end();){

            const auto& music = *it;

            if(!music || !music->isValid()){

                it = impl->activeMusicStreams.erase(it);
                continue;
            }

            ::UpdateMusicStream(music->native());

            if(!::IsMusicStreamPlaying(music->native())){

                it = impl->activeMusicStreams.erase(it);

            }else{

                ++it;
            }
        }
    }
}