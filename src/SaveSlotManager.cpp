#include "Kotoba/Systems/Persistency/SaveSlotManager.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include "Kotoba/Systems/Platform/TimeInfo.hpp"
#include "Kotoba/Systems/Resources/Filesystem/NativeFilesystem.hpp"
#include <optional>
#include <string_view>
#include <vector>

namespace Kotoba{

    std::filesystem::path SaveSlotManager::slotPath(const std::filesystem::path& location, u32 slotIndex) const{

            auto target = location / ("saveSlot_" + std::to_string(slotIndex) + ".save");

            auto resolvedPath = filesystem.resolve(target);

            if(!resolvedPath) throw Kotoba::IOException("Cannot save to the given location because it's outside the project root: " + target.string(), ErrorCode::InvalidArgument);

            return *resolvedPath;
        }

        bool SaveSlotManager::saveSlot(const std::filesystem::path& location, u32 slotIndex, std::string_view sceneId, const SharedData& globalEntries, std::string note){

            auto target = slotPath(location, slotIndex);

            SaveSlotData data{
                .schemaVersion = 1,
                .slotIndex = slotIndex,
                .sceneID = std::string{sceneId},
                .savedAtUnixMs = systemClock.unixTimeStamp(),
                .note = note,
                .globals = codec.encodeVariables(globalEntries)
            };  

            const auto bytesOpt = saveSlotEncoder.encode(data);

            if(!bytesOpt) return false;
            
            const auto& bytes = *bytesOpt;

            const std::string_view payload{reinterpret_cast<const char*>(bytes.data()), bytes.size()};

            if(!filesystem.exists(target)) return filesystem.create(target, payload);

            return filesystem.overwrite(target, payload);
        }   

        std::optional<SaveSlotData> SaveSlotManager::loadSlot(const std::filesystem::path& location, u32 slotIndex) const{

            const auto target = slotPath(location, slotIndex);

            if(!filesystem.exists(target)) return std::nullopt;

            const auto rawOpt = filesystem.readBytes(target);

            if(!rawOpt) return std::nullopt;

            const auto& raw = *rawOpt;

            const std::span<const u8> fileSpan{reinterpret_cast<const u8*>(raw.data()), raw.size()};

            auto data = saveSlotEncoder.decode(fileSpan);

            if(!data) return std::nullopt;
    
            for(const auto& [key, entry] : data->globals){

                std::any decodedValue = codec.decode(entry.typeID, std::span<const u8>{entry.data});

                if(!decodedValue.has_value()) return std::nullopt;
            }

            return data;
        }

        bool SaveSlotManager::deleteSlot(const std::filesystem::path& location, u32 slotIndex) const{

            auto target = slotPath(location, slotIndex);

            return filesystem.remove(target);
        }   

        std::vector<SaveSlotData> SaveSlotManager::listSlots(const std::filesystem::path& location, u32 maxSlots) const{

            std::vector<SaveSlotData> slots{};

            slots.reserve(maxSlots);

            //All savefiles must be kept inside the same folder and be numbered consecutively
            for(u32 x = 0; x < maxSlots; x ++){

                auto slot = loadSlot(location, x);

                if(!slot) continue;

                slots.push_back(*slot);
            }

            return slots;
        }
    }
