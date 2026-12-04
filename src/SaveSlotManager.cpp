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
    /**
    - Resolves and validates the filesystem path for a save slot file.
    - @param location Base directory path for save slots.
    - @param slotIndex Target save slot number.
    - @return Resolved path to `saveSlot_<slotIndex>.save`.
    - @throws IOException If the resolved path falls outside the project root.
    */
    std::filesystem::path SaveSlotManager::slotPath(const std::filesystem::path& location, u32 slotIndex) const{

            auto target = location / ("saveSlot_" + std::to_string(slotIndex) + ".save");

            auto resolvedPath = filesystem.resolve(target);

            if(!resolvedPath) throw Kotoba::IOException("Cannot save to the given location because it's outside the project root: " + target.string(), ErrorCode::InvalidArgument);

            return *resolvedPath;
        }
        /**
        - Serializes and writes a save slot containing current global variables and metadata.
        - Creates the save file if absent, or overwrites it if it already exists.
        - @param location Base directory path for save slots.
        - @param slotIndex Target save slot number.
        - @param sceneId Active scene identifier recorded in the save slot.
        - @param globalEntries Shared variable store whose entries are encoded into the save.
        - @param note Optional descriptive note stored with the save slot.
        - @return True if encoding and writing succeeded, false otherwise.
        */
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
        /**
        - Reads, decodes, and validates a save slot from disk.
        - Verifies that every stored global variable can be decoded with its registered type ID.
        - @param location Base directory path for save slots.
        - @param slotIndex Target save slot number.
        - @return Decoded SaveSlotData if present and valid, or std::nullopt otherwise.
        */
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
        /**
        - Removes a save slot file from the filesystem.
        - @param location Base directory path for save slots.
        - @param slotIndex Target save slot number.
        - @return True if the file was removed, false otherwise.
        */
        bool SaveSlotManager::deleteSlot(const std::filesystem::path& location, u32 slotIndex) const{

            auto target = slotPath(location, slotIndex);

            return filesystem.remove(target);
        }   
        /**
        - Loads consecutive save slots from index `0` up to `maxSlots - 1`.
        - Skips missing or invalid slots rather than aborting the scan.
        - @param location Base directory path containing consecutive save slot files.
        - @param maxSlots Number of consecutive slot indices to inspect starting at 0.
        - @return Vector of successfully loaded SaveSlotData entries.
        - @note assumes the slots are contained in the same directory and have consecutive indices
        */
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
