#include "Kotoba/Systems/Persistency/PersistencySubsystem.hpp"

namespace Kotoba{

    bool PersistencySubsystem::createSave(const std::filesystem::path& location, u32 slotIndex, std::string_view sceneId, std::string note){

        return saveManager.saveSlot(location, slotIndex, sceneId, sharedData, std::move(note));
    }


    std::vector<SaveSlotData> PersistencySubsystem::listSaves(const std::filesystem::path& location, u32 maxSlots) const{

        return saveManager.listSlots(location, maxSlots);
    }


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


    bool PersistencySubsystem::deleteSave(const std::filesystem::path& location, u32 slotIndex) const{

        return saveManager.deleteSlot(location, slotIndex);
    }

}