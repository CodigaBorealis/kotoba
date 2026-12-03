#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include <bit>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace Kotoba::Persistence{

    //write unsigned int of 32 bits little endian
    inline void writeU32LE(std::vector<u8>& out, u32 value){

        out.push_back(static_cast<u8>(value & 0xFFu));
        out.push_back(static_cast<u8>((value >> 8) & 0xFFu));
        out.push_back(static_cast<u8>((value >> 16) & 0xFFu));
        out.push_back(static_cast<u8>((value >> 24) & 0xFFu));
    }

    //write unsigned int of 64 bits little endian

    inline void writeU64LE(std::vector<u8>& out, uint64_t value){

        for(i32 shift = 0; shift < 64; shift += 8){

            out.push_back(static_cast<u8>((value >> shift) & 0xFFu));
        }
    }

    inline void writeBytes(std::vector<uint8_t>& out, const uint8_t* ptr, size_t count){

        out.insert(out.end(), ptr, ptr + count);
    }

    inline void writeString(std::vector<uint8_t>& out, std::string_view string){

        writeU32LE(out, static_cast<uint32_t>(string.size()));
        writeBytes(out, reinterpret_cast<const uint8_t*>(string.data()), string.size());
    }

    [[nodiscard]] inline std::optional<std::vector<uint8_t>> serializeSaveSlot(const SaveSlotData& slot){

        constexpr u8 kMagic[4] = {'K', 'T', 'S', 'V'};
        constexpr u32 kHeaderSize = 4 + 4 + 4; // magic (4) + formatVersion (4) + headerSize (4)

        std::vector<uint8_t> buf{};

        buf.reserve(kHeaderSize + 32 + slot.sceneID.size() + slot.note.size() + slot.globals.size() * 32);

        // 1. Header
        writeBytes(buf, kMagic, sizeof(kMagic));
        writeU32LE(buf, slot.schemaVersion);
        writeU32LE(buf, kHeaderSize);

        // 2. Slot Metadata
        writeU32LE(buf, slot.slotIndex);
        writeString(buf, slot.sceneID);
        writeU64LE(buf, slot.savedAtUnixMs);
        writeString(buf, slot.note);
        // 3. Globals Table
        writeU32LE(buf, static_cast<uint32_t>(slot.globals.size()));

        for(const auto& [key, entry] : slot.globals){
            
            writeString(buf, key);
            writeString(buf, entry.typeID);
            writeU32LE(buf, static_cast<uint32_t>(entry.data.size()));
            writeBytes(buf, entry.data.data(), entry.data.size());
        }

        return buf;
    }
}