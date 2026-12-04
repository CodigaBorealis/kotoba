#include "Kotoba/Systems/Persistency/GlobalVariableCodec.hpp"
#include "Kotoba/Systems/Persistency/SharedData/SharedData.hpp"
#include "Kotoba/Systems/Persistency/EncodingFunctions.hpp"
namespace Kotoba{

    GlobalVariableCodec::GlobalVariableCodec(){

        using namespace Persistence;
        //bool
        registerTyped<bool>("bool", [](std::string id, bool v){

            auto s = encodeBool(v);
            s.typeID = std::move(id);
            return s;
        }, decodeBool);

        // Fixed-width numbers & characters
        registerTyped<i32>("i32", encodeTrivial<i32>, readTrivialLE<i32>);
        registerTyped<u32>("u32", encodeTrivial<u32>, readTrivialLE<u32>);
        registerTyped<f32>("f32", encodeTrivial<f32>, readTrivialLE<f32>);
        registerTyped<f64>("f64", encodeTrivial<f64>, readTrivialLE<f64>);
        registerTyped<char>("char", encodeTrivial<char>, readTrivialLE<char>);

        // Strings
        registerTyped<std::string>("string", encodeString<std::string>, decodeString<std::string>);

        // Containers
        registerTyped<std::vector<f32>>(
            "vec<f32>",
            encodeVector<f32>,
            decodeVector<f32>
        );
        registerTyped<std::array<i32, 3>>(
            "arr<i32,3>",
            encodeArray<i32, 3>,
            decodeArray<i32, 3>
        );
    }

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