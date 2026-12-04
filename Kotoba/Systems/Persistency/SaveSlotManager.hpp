#pragma once
#include "Kotoba/Systems/Persistency/GlobalVariableCodec.hpp"
#include "Kotoba/Systems/Persistency/SaveSlotEncoder.hpp"
#include "Kotoba/Systems/Persistency/SharedData/SharedData.hpp"
#include <filesystem>
#include <optional>

namespace Kotoba{

    class NativeFilesystem;
    class TimeInfo;

    class SaveSlotManager{

        public:

        explicit SaveSlotManager(NativeFilesystem& filesystem, GlobalVariableCodec codec, TimeInfo& systemClock)
            :
            filesystem(filesystem),
            codec(std::move(codec)),
            systemClock(systemClock)
            {}

        bool saveSlot(const std::filesystem::path& location, u32 slotIndex, std::string_view sceneId, const SharedData&globalEntries, std::string note = {});

        [[nodiscard]] std::vector<SaveSlotData> listSlots(const std::filesystem::path& location, u32 maxSlots) const;

        [[nodiscard]] std::optional<SaveSlotData> loadSlot(const std::filesystem::path& location, u32 slotIndex) const;

        bool deleteSlot(const std::filesystem::path& location, u32 slotIndex) const;

        private:
        
        [[nodiscard]] std::filesystem::path slotPath(const std::filesystem::path& location, u32 slotIndex) const;

        NativeFilesystem& filesystem;
        GlobalVariableCodec codec{};
        SaveSlotEncoder saveSlotEncoder{};
        TimeInfo& systemClock;
    };

}