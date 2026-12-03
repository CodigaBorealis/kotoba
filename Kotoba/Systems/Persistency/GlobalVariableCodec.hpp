#pragma once
#include <functional>
#include "Kotoba/Core/Concepts.hpp"
#include "Types.hpp"
#include <any>
#include <span>
#include <typeindex>
#include <optional>

namespace Kotoba{

    class SharedData;
    
    class GlobalVariableCodec{  

        public:

        using EncodeFn = std::function<SerializedValue(const std::any&)>;
        using DecodeFn = std::function<std::any(std::span<const u8>)>;

        template<PrimitiveData T>

        void registerPrimitive(std::string typeId, EncodeFn encode, DecodeFn decode){

            using CleanT = std::remove_cvref_t<T>;

            const std::type_index key{typeid(CleanT)};     

            typeToId[key] = typeId;

            encoders[key] = std::move(encode);

            decoders[std::move(typeId)] = std::move(decode);
        }

        [[nodiscard]] std::optional<SerializedValue> encode(const std::any& value) const;
        
        [[nodiscard]] std::any decode(std::string_view typeId, std::span<const u8> bytes) const;

        [[nodiscard]] std::unordered_map<std::string, SerializedValue> encodeVariables(const SharedData& data) const;
        private:

        std::unordered_map<std::type_index, std::string> typeToId;
        std::unordered_map<std::type_index, EncodeFn> encoders;
        std::unordered_map<std::string, DecodeFn> decoders;
    };
}