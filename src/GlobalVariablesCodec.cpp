#include "Kotoba/Systems/Persistency/GlobalVariableCodec.hpp"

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



}