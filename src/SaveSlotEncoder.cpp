#include "Kotoba/Systems/Persistency/SaveSlotEncoder.hpp"

namespace Kotoba{

    std::optional<std::vector<u8>> SaveSlotEncoder::encode(const SaveSlotData& slot) const{
    
        constexpr u8 kMagic[4] = {'K', 'T', 'S', 'V'};

        constexpr u32 kHeaderSize = 4 + 4 + 4; // magic (4) + schemaVersion (4) + headerSize (4)

        std::vector<u8> buf{};
        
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
        writeU32LE(buf, static_cast<u32>(slot.globals.size()));

        for(const auto& [key, entry] : slot.globals){

            writeString(buf, key);
            writeString(buf, entry.typeID);
            writeU32LE(buf, static_cast<u32>(entry.data.size()));
            writeBytes(buf, entry.data.data(), entry.data.size());
        }

        return buf;
    }

    void SaveSlotEncoder::writeU32LE(std::vector<u8>& out, u32 value){

        out.push_back(static_cast<u8>(value & 0xFFu));
        out.push_back(static_cast<u8>((value >> 8) & 0xFFu));
        out.push_back(static_cast<u8>((value >> 16) & 0xFFu));
        out.push_back(static_cast<u8>((value >> 24) & 0xFFu));
    }

    void SaveSlotEncoder::writeU64LE(std::vector<u8>& out, u64 value){

        for(i32 shift = 0; shift < 64; shift += 8){

            out.push_back(static_cast<u8>((value >> shift) & 0xFFu));
        }
    }

    void SaveSlotEncoder::writeBytes(std::vector<u8>& out, const u8* ptr, size_t count){

        out.insert(out.end(), ptr, ptr + count);
    }

    void SaveSlotEncoder::writeString(std::vector<u8>& out, std::string_view str){
        
        writeU32LE(out, static_cast<u32>(str.size()));
        writeBytes(out, reinterpret_cast<const u8*>(str.data()), str.size());
    }

}