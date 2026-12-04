#include "Kotoba/Systems/Persistency/SaveSlotEncoder.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include "Kotoba/Systems/Resources/Filesystem/ByteReader.hpp"
#include <cstring>
#include <span>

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

    std::optional<SaveSlotData> SaveSlotEncoder::decode(std::span<const u8> fileBytes) const{
        
        constexpr u8 kExpectedMagic[4] = {'K', 'T', 'S', 'V'};
        constexpr u32 kExpectedHeaderSize = 4 + 4 + 4; // magic (4) + schemaVersion (4) + headerSize (4)

        ByteReader reader{fileBytes, 0};

        // 1. Header
        std::vector<u8> magic{};

        if(!reader.readBytes(sizeof(kExpectedMagic), magic)) return std::nullopt;

        if(std::memcmp(magic.data(), kExpectedMagic, sizeof(kExpectedMagic)) != 0) return std::nullopt;
    

        u32 schemaVersion = 0;
        u32 headerSize = 0;

        if(!reader.readU32LE(schemaVersion) || !reader.readU32LE(headerSize)) return std::nullopt;
    
        if(headerSize != kExpectedHeaderSize || schemaVersion != 1) return std::nullopt;
    

        // 2. Slot Metadata
        SaveSlotData slot{};
        slot.schemaVersion = schemaVersion;

        if(!reader.readU32LE(slot.slotIndex) || !reader.readString(slot.sceneID) || !reader.readU64LE(slot.savedAtUnixMs) || !reader.readString(slot.note)) return std::nullopt;
        

        // 3. Globals Table
        u32 globalCount = 0;

        if(!reader.readU32LE(globalCount)) return std::nullopt;
    

        // Guard against corrupted globalCount trying to allocate gigabytes up front
        if(reader.remaining() < globalCount) return std::nullopt;
        

        for(u32 x = 0; x < globalCount; ++x){
                
            std::string key{};
            std::string typeId{};
            u32 payloadSize = 0;
            std::vector<u8> payloadBytes{};

            if(!reader.readString(key) || !reader.readString(typeId) || !reader.readU32LE(payloadSize) || !reader.readBytes(payloadSize, payloadBytes))  return std::nullopt;
            
            slot.globals.emplace(std::move(key),SerializedValue{.typeID = std::move(typeId),.data = std::move(payloadBytes)});
        }

        return slot;

    }

}