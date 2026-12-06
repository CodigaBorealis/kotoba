#pragma once
#include "Kotoba/Systems/Input/Types.hpp"
#include <unordered_map>
#include <utility>
#include <vector>

namespace Kotoba{

    /*
    *Represents a component that can react to a given set of inputs
    */

    struct InputComponent{

        std::vector<InputDevice::InputSignal> watchedSignals{};
        std::vector<InputDevice::Binding> bindings{};
        std::vector<InputDevice::Event> eventQueue{};

        void addBinding(InputDevice::Condition condition, InputDevice::Action action){

        bindings.emplace_back(InputDevice::Binding{std::move(condition), std::move(action)});
    }
        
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

      using StateValue = std::variant<
        bool,
        i32,
        i64,
        f32,
        f64,
        std::string,
        std::vector<bool>,
        std::vector<i32>,
        std::vector<i64>,
        std::vector<f32>,
        std::vector<f64>,
        std::vector<std::string>
    >;

    /*
    *Represents a component that can have an internal state
    */

    struct StateComponent{

        std::unordered_map<std::string, StateValue> values{};

        template<typename T>

        void set(const std::string& key, T&& value){

            values.insert_or_assign(key, StateValue{std::forward<T>(value)});
        }

        template<typename T>

        T* get(const std::string& key){

            auto it = values.find(key);

            if(it == values.end()) return nullptr;

            return std::get_if<T>(&it->second);
        }

        bool contains(const std::string& key) const{

            return values.contains(key);
        }

        void erase(const std::string& key){

            values.erase(key);
        }
    };
    /*
    *Represents a component that can have hold dialogue state
    */
    struct DialogueComponent{

        std::vector<std::string> lines{};
        usize currentLine{0};
        bool active{false};
        bool finished{false};

        bool next(){

            if(!active || finished || lines.empty()) return false;

            if(currentLine + 1 >= lines.size()){

                finished = true;

                return false;
            }

            ++currentLine;

            return true;
        }

        bool previous(){

            if(!active || currentLine == 0) return false;

            --currentLine;

            finished = false;

            return true;
        }

        const std::string* current() const{

            if(lines.empty() || currentLine >= lines.size()) return nullptr;

            return &lines[currentLine];
        }
    };

    template<> inline constexpr bool IsComponent<InputComponent> = true;
    template<> inline constexpr bool IsComponent<PointerTargetComponent> = true;
    template<> inline constexpr bool IsComponent<PointerModifierComponent> = true;
    template<> inline constexpr bool IsComponent<StateComponent> = true;
    template<> inline constexpr bool IsComponent<DialogueComponent> = true;

}
