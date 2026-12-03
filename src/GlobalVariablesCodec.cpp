#include "Kotoba/Systems/Persistency/GlobalVariableCodec.hpp"
#include "Kotoba/Systems/Persistency/SharedData/SharedData.hpp"

namespace Kotoba{

    std::optional<SerializedValue> GlobalVariableCodec::encode(const std::any& value) const{

        auto it = encoders.find(std::type_index{value.type()});

        if(it == encoders.end()) return std::nullopt;

        return it->second(value);
    }
    
    std::any GlobalVariableCodec::decode(std::string_view typeId, std::span<const u8> bytes) const{

        auto it = decoders.find(std::string{typeId});

        if (it == decoders.end()) return {};

        return it->second(bytes);
    }

    std::unordered_map<std::string, SerializedValue> GlobalVariableCodec::encodeVariables(const SharedData& data) const{

        std::unordered_map<std::string, SerializedValue> encoded{};

        encoded.reserve(data.size());
        
        for(const auto& [key, value] : data.entries()){

            if(auto serialized = encode(value); serialized.has_value()){

                encoded.emplace(key, std::move(*serialized));
            }
        }

        return encoded;
    }

}