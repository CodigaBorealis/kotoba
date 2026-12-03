#include "Kotoba/Systems/Persistency/PersistencySubsystem.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include <vector>

namespace Kotoba{

    bool PersistencySubsystem::createSave(const std::filesystem::path& location, u32 slot, std::string currentScene){

        return saveManager.saveSlot(location, slot, std::move(currentScene), globalVariables);
    }

    std::optional<std::string> PersistencySubsystem::loadSave(const std::filesystem::path& location, u32 slot){
        
        auto data = saveManager.loadSlot(location, slot);

        if(!data) return std::nullopt;
        
        //process the variables and restore state

        return data->sceneID;
    }

    bool PersistencySubsystem::deleteSave(const std::filesystem::path& location, u32 slot){

        return saveManager.deleteSlot(location, slot);
    }

    std::vector<SaveSlotData> PersistencySubsystem::listSaves(const std::filesystem::path& location, u32 maxSlots){

        return saveManager.listSlots(location, maxSlots);
    }

}