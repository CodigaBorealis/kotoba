#pragma once
#include <variant>
#include "Kotoba/Core/Resources.hpp"

namespace Kotoba{

    enum class PlaybackState{

        Stopped,
        Playing,
        Paused
    };

    enum class CommandType{

        Play,
        Stop,
        Volume,
        Pitch,
        Pan
    };

    using AudioResource = std::variant<std::shared_ptr<Sound>, std::shared_ptr<Music>, std::monostate>;

    struct AudioCommand{

        AudioResource data{};
        f32 volume{1};
        f32 pitch{1};
        f32 pan{0};
        PlaybackState state{PlaybackState::Stopped};
        CommandType type{CommandType::Play};
        bool play{true};
        bool looping{false};
    };

}