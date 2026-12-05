#pragma once
#include "Kotoba/Systems/Input/Types.hpp"
#include <vector>

namespace Kotoba{

    /*
    *Represents a component that can react to a given set of inputs
    */

    struct InputComponent{

        std::vector<InputDevice::InputSignal> watchedSignals{};
        std::vector<InputDevice::Binding> bindings{};
        std::vector<InputDevice::Event> eventQueue{};
        
    };

    struct PointerTargetComponent{

        i32 priority{0};
        bool enabled{true};
        bool blocksPointer{true};
    };

    /*
    *Represents a component that can modify the cursor pointer
    */

    struct PointerModifierComponent{

        InputDevice::Mouse::MousePointerStyle style{InputDevice::Mouse::MousePointerStyle::Default};
    };

    template<> inline constexpr bool IsComponent<InputComponent> = true;
    template<> inline constexpr bool IsComponent<PointerTargetComponent> = true;
    template<> inline constexpr bool IsComponent<PointerModifierComponent> = true;

}