#include "Kotoba/Systems/Persistency/PersistencySubsystem.hpp"

namespace Kotoba{
    /**
    - Creates a new save slot at the specified location using the current shared state.
    - @param location Directory path where save files are stored.
    - @param slotIndex Target save slot index.
    - @param sceneId Identifier of the active scene being saved.
    - @param note Optional user or system note attached to the save.
    - @return True if the save slot was written successfully, false otherwise.
    */
    bool PersistencySubsystem::createSave(const std::filesystem::path& location, u32 slotIndex, std::string_view sceneId, std::string note){

        return saveManager.saveSlot(location, slotIndex, sceneId, sharedData, std::move(note));
    }

    /**
    - Lists available save slots at the specified location up to a maximum count.
    - @param location Directory path containing save files.
    - @param maxSlots Maximum number of slots to inspect.
    - @return Vector of decoded save slot metadata and data entries.
    - @note expects save slots indices to be contiguous
    */
    std::vector<SaveSlotData> PersistencySubsystem::listSaves(const std::filesystem::path& location, u32 maxSlots) const{

        return saveManager.listSlots(location, maxSlots);
    }

    /**
    - Loads a save slot, decodes its global variables into shared data, and returns the saved scene ID.
    - @param location Directory path containing save files.
    - @param slotIndex Target save slot index to load.
    - @return Saved scene identifier on success, or an empty string if loading or decoding fails.
    */
    std::string PersistencySubsystem::loadSave(const std::filesystem::path& location, u32 slotIndex){

        auto data = saveManager.loadSlot(location, slotIndex);

        if(!data) return {};

        for(const auto& [key, entry] : data->globals){

            std::any decoded = codec.decode(entry.typeID, std::span<const u8>{entry.data});

            if(!decoded.has_value()) return {};

            sharedData.setAny(key, std::move(decoded));
        }

        return data->sceneID;
    }
    /**
    - Deletes a save slot at the specified location.
    - @param location Directory path containing save files.
    - @param slotIndex Target save slot index to remove.
    - @return True if the save slot was deleted, false otherwise.
    */

    bool PersistencySubsystem::deleteSave(const std::filesystem::path& location, u32 slotIndex) const{

        return saveManager.deleteSlot(location, slotIndex);
    }

}