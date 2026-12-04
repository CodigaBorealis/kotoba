#pragma once
#include "Kotoba/Core/Types.hpp"
#include <string>
#include <vector>
#include <unordered_map>

namespace Kotoba{

    struct SerializedValue{

        std::string typeID{};
        std::vector<u8> data{};
    };

    struct SaveSlotData{

        u32 schemaVersion{1};
        u32 slotIndex{1};
        std::string sceneID{};
        u64 savedAtUnixMs{0};
        std::string note{};
        std::unordered_map<std::string, SerializedValue> globals;
    };
}