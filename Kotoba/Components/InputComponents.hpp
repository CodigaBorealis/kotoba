#pragma once
#include "Kotoba/Systems/Input/Types.hpp"
#include <unordered_map>
#include <utility>
#include <vector>
#include <nlohmann/json.hpp>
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
    };

    template<> inline constexpr bool IsComponent<InputComponent> = true;
    template<> inline constexpr bool IsComponent<PointerTargetComponent> = true;
    template<> inline constexpr bool IsComponent<PointerModifierComponent> = true;
    template<> inline constexpr bool IsComponent<StateComponent> = true;
    template<> inline constexpr bool IsComponent<DialogueComponent> = true;

}

namespace nlohmann{

    template<>

    struct adl_serializer<Kotoba::InputDevice::Mouse::Button>{

        using Button = Kotoba::InputDevice::Mouse::Button;

        static void to_json(json& j, const Button& btn){

            switch (btn){

                case Button::Left: j = "Left"; break;
                case Button::Right: j = "Right"; break;
                case Button::Middle: j = "Middle"; break;
                case Button::Side: j = "Side"; break;
                case Button::Extra: j = "Extra"; break;
                case Button::Forward: j = "Forward"; break;
                case Button::Back: j = "Back"; break;
                default: j = "Left"; break;
            }
        }

        static void from_json(const json& j, Button& btn){

            if(j.is_string()){

                const auto val = j.get<std::string>();

                if(val == "Right") btn = Button::Right;

                else if(val == "Middle") btn = Button::Middle;

                else if(val == "Side") btn = Button::Side;

                else if(val == "Extra") btn = Button::Extra;

                else if(val == "Forward") btn = Button::Forward;

                else if(val == "Back") btn = Button::Back;

                else btn = Button::Left;

            }else if (j.is_number_integer()){

                btn = static_cast<Button>(j.get<int>());
            }
        }
    };
    
    template<>

    struct adl_serializer<Kotoba::InputDevice::Keyboard::Button>{

        using Button = Kotoba::InputDevice::Keyboard::Button;

        static void to_json(json& j, const Button& btn){

            switch(btn){

                case Button::Null: j = "Null"; break;
                case Button::Apostrophe: j = "Apostrophe"; break;
                case Button::Comma: j = "Comma"; break;
                case Button::Minus: j = "Minus"; break;
                case Button::Period: j = "Period"; break;
                case Button::Slash: j = "Slash"; break;
                case Button::Zero: j = "Zero"; break;
                case Button::One: j = "One"; break;
                case Button::Two: j = "Two"; break;
                case Button::Three: j = "Three"; break;
                case Button::Four: j = "Four"; break;
                case Button::Five: j = "Five"; break;
                case Button::Six: j = "Six"; break;
                case Button::Seven: j = "Seven"; break;
                case Button::Eight: j = "Eight"; break;
                case Button::Nine: j = "Nine"; break;
                case Button::Semicolon: j = "Semicolon"; break;
                case Button::Equal: j = "Equal"; break;
                case Button::A: j = "A"; break;
                case Button::B: j = "B"; break;
                case Button::C: j = "C"; break;
                case Button::D: j = "D"; break;
                case Button::E: j = "E"; break;
                case Button::F: j = "F"; break;
                case Button::G: j = "G"; break;
                case Button::H: j = "H"; break;
                case Button::I: j = "I"; break;
                case Button::J: j = "J"; break;
                case Button::K: j = "K"; break;
                case Button::L: j = "L"; break;
                case Button::M: j = "M"; break;
                case Button::N: j = "N"; break;
                case Button::O: j = "O"; break;
                case Button::P: j = "P"; break;
                case Button::Q: j = "Q"; break;
                case Button::R: j = "R"; break;
                case Button::S: j = "S"; break;
                case Button::T: j = "T"; break;
                case Button::U: j = "U"; break;
                case Button::V: j = "V"; break;
                case Button::W: j = "W"; break;
                case Button::X: j = "X"; break;
                case Button::Y: j = "Y"; break;
                case Button::Z: j = "Z"; break;
                case Button::LeftBracket: j = "LeftBracket"; break;
                case Button::Backslash: j = "Backslash"; break;
                case Button::RightBracket: j = "RightBracket"; break;
                case Button::Grave: j = "Grave"; break;
                case Button::Space: j = "Space"; break;
                case Button::Escape: j = "Escape"; break;
                case Button::Enter: j = "Enter"; break;
                case Button::Tab: j = "Tab"; break;
                case Button::Backspace: j = "Backspace"; break;
                case Button::Insert: j = "Insert"; break;
                case Button::Delete: j = "Delete"; break;
                case Button::Right: j = "Right"; break;
                case Button::Left: j = "Left"; break;
                case Button::Down: j = "Down"; break;
                case Button::Up: j = "Up"; break;
                case Button::PageUp: j = "PageUp"; break;
                case Button::PageDown: j = "PageDown"; break;
                case Button::Home: j = "Home"; break;
                case Button::End: j = "End"; break;
                case Button::CapsLock: j = "CapsLock"; break;
                case Button::ScrollLock: j = "ScrollLock"; break;
                case Button::NumLock: j = "NumLock"; break;
                case Button::PrintScreen: j = "PrintScreen"; break;
                case Button::Pause: j = "Pause"; break;
                case Button::F1: j = "F1"; break;
                case Button::F2: j = "F2"; break;
                case Button::F3: j = "F3"; break;
                case Button::F4: j = "F4"; break;
                case Button::F5: j = "F5"; break;
                case Button::F6: j = "F6"; break;
                case Button::F7: j = "F7"; break;
                case Button::F8: j = "F8"; break;
                case Button::F9: j = "F9"; break;
                case Button::F10: j = "F10"; break;
                case Button::F11: j = "F11"; break;
                case Button::F12: j = "F12"; break;
                case Button::Keypad0: j = "Keypad0"; break;
                case Button::Keypad1: j = "Keypad1"; break;
                case Button::Keypad2: j = "Keypad2"; break;
                case Button::Keypad3: j = "Keypad3"; break;
                case Button::Keypad4: j = "Keypad4"; break;
                case Button::Keypad5: j = "Keypad5"; break;
                case Button::Keypad6: j = "Keypad6"; break;
                case Button::Keypad7: j = "Keypad7"; break;
                case Button::Keypad8: j = "Keypad8"; break;
                case Button::Keypad9: j = "Keypad9"; break;
                case Button::KeypadDecimal: j = "KeypadDecimal";  break;
                case Button::KeypadDivide: j = "KeypadDivide";   break;
                case Button::KeypadMultiply: j = "KeypadMultiply"; break;
                case Button::KeypadSubtract: j = "KeypadSubtract"; break;
                case Button::KeypadAdd: j = "KeypadAdd"; break;
                case Button::KeypadEnter: j = "KeypadEnter"; break;
                case Button::KeypadEqual: j = "KeypadEqual"; break;
                case Button::LeftShift: j = "LeftShift"; break;
                case Button::LeftControl: j = "LeftControl"; break;
                case Button::LeftAlt: j = "LeftAlt"; break;
                case Button::LeftSuper: j = "LeftSuper"; break;
                case Button::RightShift: j = "RightShift"; break;
                case Button::RightControl: j = "RightControl"; break;
                case Button::RightAlt: j = "RightAlt"; break;
                case Button::RightSuper: j = "RightSuper"; break;
                case Button::KeyboardMenu: j = "KeyboardMenu"; break;
                default: j = "Null"; break;
            }
        }

        static void from_json(const json& j, Button& btn){

            if(j.is_string()){

                const auto val = j.get<std::string>();

                if(val == "Apostrophe") btn = Button::Apostrophe;

                else if(val == "Comma") btn = Button::Comma;

                else if(val == "Minus") btn = Button::Minus;

                else if(val == "Period") btn = Button::Period;

                else if(val == "Slash") btn = Button::Slash;

                else if(val == "Zero") btn = Button::Zero;

                else if(val == "One") btn = Button::One;

                else if(val == "Two") btn = Button::Two;

                else if(val == "Three") btn = Button::Three;

                else if(val == "Four") btn = Button::Four;

                else if(val == "Five") btn = Button::Five;

                else if(val == "Six") btn = Button::Six;

                else if(val == "Seven") btn = Button::Seven;

                else if(val == "Eight") btn = Button::Eight;

                else if(val == "Nine") btn = Button::Nine;

                else if(val == "Semicolon") btn = Button::Semicolon;

                else if(val == "Equal") btn = Button::Equal;

                else if(val == "A") btn = Button::A;

                else if(val == "B") btn = Button::B;

                else if(val == "C") btn = Button::C;

                else if(val == "D") btn = Button::D;

                else if(val == "E") btn = Button::E;

                else if(val == "F") btn = Button::F;

                else if(val == "G") btn = Button::G;

                else if(val == "H") btn = Button::H;

                else if(val == "I") btn = Button::I;

                else if(val == "J") btn = Button::J;

                else if(val == "K") btn = Button::K;

                else if(val == "L") btn = Button::L;

                else if(val == "M") btn = Button::M;

                else if(val == "N") btn = Button::N;

                else if(val == "O") btn = Button::O;

                else if(val == "P") btn = Button::P;

                else if(val == "Q") btn = Button::Q;

                else if(val == "R") btn = Button::R;

                else if(val == "S") btn = Button::S;

                else if(val == "T") btn = Button::T;

                else if(val == "U") btn = Button::U;

                else if(val == "V") btn = Button::V;

                else if(val == "W") btn = Button::W;

                else if(val == "X") btn = Button::X;

                else if(val == "Y") btn = Button::Y;

                else if(val == "Z") btn = Button::Z;

                else if(val == "LeftBracket") btn = Button::LeftBracket;

                else if(val == "Backslash") btn = Button::Backslash;

                else if(val == "RightBracket") btn = Button::RightBracket;

                else if(val == "Grave") btn = Button::Grave;

                else if(val == "Space") btn = Button::Space;

                else if(val == "Escape") btn = Button::Escape;

                else if(val == "Enter") btn = Button::Enter;

                else if(val == "Tab") btn = Button::Tab;

                else if(val == "Backspace") btn = Button::Backspace;

                else if(val == "Insert") btn = Button::Insert;

                else if(val == "Delete") btn = Button::Delete;

                else if(val == "Right") btn = Button::Right;

                else if(val == "Left") btn = Button::Left;

                else if(val == "Down") btn = Button::Down;

                else if(val == "Up") btn = Button::Up;

                else if(val == "PageUp") btn = Button::PageUp;

                else if(val == "PageDown") btn = Button::PageDown;

                else if(val == "Home") btn = Button::Home;

                else if(val == "End") btn = Button::End;

                else if(val == "CapsLock") btn = Button::CapsLock;

                else if(val == "ScrollLock") btn = Button::ScrollLock;

                else if(val == "NumLock") btn = Button::NumLock;

                else if(val == "PrintScreen") btn = Button::PrintScreen;

                else if(val == "Pause") btn = Button::Pause;

                else if(val == "F1")btn = Button::F1;

                else if(val == "F2") btn = Button::F2;

                else if(val == "F3") btn = Button::F3;

                else if(val == "F4") btn = Button::F4;

                else if(val == "F5") btn = Button::F5;

                else if(val == "F6") btn = Button::F6;

                else if(val == "F7") btn = Button::F7;

                else if(val == "F8") btn = Button::F8;

                else if(val == "F9") btn = Button::F9;

                else if(val == "F10") btn = Button::F10;

                else if(val == "F11") btn = Button::F11;

                else if(val == "F12") btn = Button::F12;

                else if(val == "Keypad0") btn = Button::Keypad0;

                else if(val == "Keypad1") btn = Button::Keypad1;

                else if(val == "Keypad2") btn = Button::Keypad2;

                else if(val == "Keypad3") btn = Button::Keypad3;

                else if(val == "Keypad4") btn = Button::Keypad4;

                else if(val == "Keypad5") btn = Button::Keypad5;

                else if(val == "Keypad6") btn = Button::Keypad6;

                else if(val == "Keypad7") btn = Button::Keypad7;

                else if(val == "Keypad8") btn = Button::Keypad8;

                else if(val == "Keypad9") btn = Button::Keypad9;

                else if(val == "KeypadDecimal") btn = Button::KeypadDecimal;

                else if(val == "KeypadDivide") btn = Button::KeypadDivide;

                else if(val == "KeypadMultiply") btn = Button::KeypadMultiply;

                else if(val == "KeypadSubtract") btn = Button::KeypadSubtract;

                else if(val == "KeypadAdd") btn = Button::KeypadAdd;

                else if(val == "KeypadEnter") btn = Button::KeypadEnter;

                else if(val == "KeypadEqual") btn = Button::KeypadEqual;

                else if(val == "LeftShift") btn = Button::LeftShift;

                else if(val == "LeftControl") btn = Button::LeftControl;

                else if(val == "LeftAlt") btn = Button::LeftAlt;

                else if(val == "LeftSuper") btn = Button::LeftSuper;

                else if(val == "RightShift") btn = Button::RightShift;

                else if(val == "RightControl") btn = Button::RightControl;

                else if(val == "RightAlt") btn = Button::RightAlt;

                else if(val == "RightSuper") btn = Button::RightSuper;

                else if(val == "KeyboardMenu") btn = Button::KeyboardMenu;

                else btn = Button::Null;
            
            }else if (j.is_number_integer()){

                btn = static_cast<Button>(j.get<int>());
            }
        }
    };

    template<>

    struct adl_serializer<Kotoba::InputDevice::InputSignal>{

        using MouseButton = Kotoba::InputDevice::Mouse::Button;

        using KeyButton   = Kotoba::InputDevice::Keyboard::Button;

        static void to_json(json& j, const Kotoba::InputDevice::InputSignal& signal){

            std::visit([&j](const auto& btn){

                using T = std::decay_t<decltype(btn)>;

                if constexpr(std::is_same_v<T, MouseButton>){

                    j = json{{"device", "Mouse"}, {"button", btn}};

                }else if constexpr (std::is_same_v<T, KeyButton>){

                    j = json{{"device", "Keyboard"}, {"button", btn}};
                }

            }, signal);
        }

        static void from_json(const json& j, Kotoba::InputDevice::InputSignal& signal){

            const std::string device = j.at("device").get<std::string>();

            if (device == "Mouse"){

                MouseButton btn{};

                if (j.contains("button")) j.at("button").get_to(btn);

                signal = btn;

            }else if (device == "Keyboard"){

                KeyButton btn{};

                if (j.contains("button")) j.at("button").get_to(btn);

                signal = btn;
            }
        }
    };

    template<>

    struct adl_serializer<Kotoba::InputComponent>{

        static void to_json(json& j, const Kotoba::InputComponent& component){

            j = json{{"watchedSignals", component.watchedSignals}};
        }

        static void from_json(const json& j, Kotoba::InputComponent& component){

            if(j.contains("watchedSignals"))  j.at("watchedSignals").get_to(component.watchedSignals);
            
        }
    };

    template<>

    struct adl_serializer<Kotoba::PointerTargetComponent>{

        static void to_json(json& j, const Kotoba::PointerTargetComponent& component){

            j = json{
                {"priority", component.priority},
                {"enabled", component.enabled},
                {"blocksPointer", component.blocksPointer}
            };
        }

        static void from_json(const json& j, Kotoba::PointerTargetComponent& component){

            if (j.contains("priority")) j.at("priority").get_to(component.priority);
            if (j.contains("enabled")) j.at("enabled").get_to(component.enabled);
            if (j.contains("blocksPointer")) j.at("blocksPointer").get_to(component.blocksPointer);
        }
    };

    template<>

    struct adl_serializer<Kotoba::InputDevice::Mouse::MousePointerStyle>{

        using Style = Kotoba::InputDevice::Mouse::MousePointerStyle;

        static void to_json(json& j, const Style& style) {
            switch (style){

                case Style::Default: j = "Default"; break;
                case Style::Arrow: j = "Arrow"; break;
                case Style::Ibeam: j = "Ibeam"; break;
                case Style::Crosshair: j = "Crosshair"; break;
                case Style::PointingHand: j = "PointingHand"; break;
                case Style::HorizontalResize: j = "HorizontalResize"; break;
                case Style::VerticalResize: j = "VerticalResize"; break;
                case Style::DiagonalDownwardsResize: j = "DiagonalDownwardsResize"; break;
                case Style::DiagonalUpwardsResize: j = "DiagonalUpwardsResize"; break;
                case Style::AllResize: j = "AllResize"; break;
                case Style::NotAllowed: j = "NotAllowed"; break;
                default: j = "Default"; break;
            }
        }

        static void from_json(const json& j, Style& style) {

            if (j.is_string()) {

                const auto val = j.get<std::string>();

                if (val == "Default") style = Style::Default;

                else if (val == "Arrow") style = Style::Arrow;

                else if (val == "Ibeam") style = Style::Ibeam;

                else if (val == "Crosshair") style = Style::Crosshair;

                else if (val == "PointingHand") style = Style::PointingHand;

                else if (val == "HorizontalResize") style = Style::HorizontalResize;

                else if (val == "VerticalResize") style = Style::VerticalResize;

                else if (val == "DiagonalDownwardsResize") style = Style::DiagonalDownwardsResize;

                else if (val == "DiagonalUpwardsResize") style = Style::DiagonalUpwardsResize;

                else if (val == "AllResize") style = Style::AllResize;

                else if (val == "NotAllowed") style = Style::NotAllowed;

                else style = Style::Default;

            }else if (j.is_number_integer()){

                style = static_cast<Style>(j.get<int>());

            }
        }
    };

    template<>

    struct adl_serializer<Kotoba::PointerModifierComponent>{

        static void to_json(json& j, const Kotoba::PointerModifierComponent& component){

            j = json{{"style", component.style}};
        }

        static void from_json(const json& j, Kotoba::PointerModifierComponent& component){

            if (j.contains("style")) j.at("style").get_to(component.style);
        }
    };

    template<>

    struct adl_serializer<Kotoba::StateValue>{

        static void to_json(json& j, const Kotoba::StateValue& val){

            std::visit([&j](const auto& v){

                using T = std::decay_t<decltype(v)>;

                if constexpr (std::is_same_v<T, bool>){

                    j = json{{"type", "bool"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, Kotoba::i32>){

                    j = json{{"type", "i32"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, Kotoba::i64>){

                    j = json{{"type", "i64"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, Kotoba::f32>){

                    j = json{{"type", "f32"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, Kotoba::f64>){

                    j = json{{"type", "f64"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, std::string>){

                    j = json{{"type", "string"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, std::vector<bool>>){

                    j = json{{"type", "bool[]"}, {"value", v}};

                } else if constexpr (std::is_same_v<T, std::vector<Kotoba::i32>>){

                    j = json{{"type", "i32[]"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, std::vector<Kotoba::i64>>){

                    j = json{{"type", "i64[]"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, std::vector<Kotoba::f32>>){

                    j = json{{"type", "f32[]"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, std::vector<Kotoba::f64>>){

                    j = json{{"type", "f64[]"}, {"value", v}};

                }else if constexpr (std::is_same_v<T, std::vector<std::string>>){

                    j = json{{"type", "string[]"}, {"value", v}};
            }
            }, val);
        }

        static void from_json(const json& j, Kotoba::StateValue& val){

            const std::string type = j.at("type").get<std::string>();

            const auto& v = j.at("value");

            if(type == "bool")val = v.get<bool>();

            else if(type == "i32") val = v.get<Kotoba::i32>();
            
            else if(type == "i64") val = v.get<Kotoba::i64>();
            
            else if(type == "f32") val = v.get<Kotoba::f32>();
            
            else if(type == "f64") val = v.get<Kotoba::f64>();
            
            else if(type == "string") val = v.get<std::string>();
            
            else if(type == "bool[]") val = v.get<std::vector<bool>>();
            
            else if(type == "i32[]") val = v.get<std::vector<Kotoba::i32>>();
            
            else if(type == "i64[]") val = v.get<std::vector<Kotoba::i64>>();
            
            else if(type == "f32[]") val = v.get<std::vector<Kotoba::f32>>();
            
            else if(type == "f64[]") val = v.get<std::vector<Kotoba::f64>>();
            
            else if(type == "string[]") val = v.get<std::vector<std::string>>();
        }
    };

    template<>

    struct adl_serializer<Kotoba::StateComponent>{

        static void to_json(json& j, const Kotoba::StateComponent& component){

            j = json{{"values", component.values}};
        }

        static void from_json(const json& j, Kotoba::StateComponent& component){

            if (j.contains("values")) j.at("values").get_to(component.values);
        }
    };

    template<>

    struct adl_serializer<Kotoba::DialogueComponent>{

        static void to_json(json& j, const Kotoba::DialogueComponent& component){

            j = json{
                {"lines", component.lines},
                {"currentLine", component.currentLine},
                {"active", component.active},
                {"finished", component.finished}
            };
        }

        static void from_json(const json& j, Kotoba::DialogueComponent& component){

            if (j.contains("lines")) j.at("lines").get_to(component.lines);
            if (j.contains("currentLine")) j.at("currentLine").get_to(component.currentLine);
            if (j.contains("active")) j.at("active").get_to(component.active);
            if (j.contains("finished")) j.at("finished").get_to(component.finished);
        }
    };

}