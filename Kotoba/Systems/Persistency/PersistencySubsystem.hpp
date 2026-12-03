#pragma once

#include "Kotoba/Systems/Persistency/GlobalVariableCodec.hpp"
#include "Kotoba/Systems/Persistency/SaveSlotManager.hpp"
#include "Kotoba/Systems/Persistency/SharedData/SharedData.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include <optional>
#include <vector>

namespace Kotoba{

    class NativeFilesystem;
    class TimeInfo;

    class PersistencySubsystem{

        public:

        explicit PersistencySubsystem(NativeFilesystem& filesystem, TimeInfo& systemClock)
            :
            saveManager(filesystem, codec, systemClock)
            {}
        
        bool createSave(const std::filesystem::path& location, u32 slotIndex, std::string currentScene);
        std::optional<std::string> loadSave(const std::filesystem::path& location, u32 slotIndex);
        bool deleteSave(const std::filesystem::path& location, u32 slotIndex);
        std::vector<SaveSlotData> listSaves(const std::filesystem::path& location, u32 maxSlots);

        private:

        GlobalVariableCodec codec;
        SaveSlotManager saveManager;
        SharedData globalVariables;
    };
}