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
        std::string metadata{};
        std::unordered_map<std::string, SerializedValue> globals;
    };
}