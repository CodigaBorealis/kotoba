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
        
        SaveSlotManager& saveData(){

            return saveManager;
        }

        SharedData& globalData(){

            return globalVariables;
        }
        
        private:

        GlobalVariableCodec codec;
        SaveSlotManager saveManager;
        SharedData globalVariables;
    };
}