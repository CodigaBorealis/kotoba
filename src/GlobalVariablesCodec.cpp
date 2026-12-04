#include "Kotoba/Systems/Persistency/GlobalVariableCodec.hpp"
#include "Kotoba/Systems/Persistency/SharedData/SharedData.hpp"
#include "Kotoba/Systems/Persistency/EncodingFunctions.hpp"
namespace Kotoba{
    /**
    - Constructs the global variable codec and registers built-in type encoders and decoders.
    - Supports `bool`, `i32`, `u32`, `f32`, `f64`, `char`, `std::string`,
    - `std::vector<f32>`, and `std::array<i32, 3>`.
    */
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
    /**
    - Encodes a type-erased global variable into a serialized representation.
    - @param value Type-erased value held in a std::any.
    - @return Serialized value if the contained type is registered, or std::nullopt otherwise.
    */
    std::optional<SerializedValue> GlobalVariableCodec::encode(const std::any& value) const{

        auto it = encoders.find(std::type_index{value.type()});

        if(it == encoders.end()) return std::nullopt;

        return it->second(value);
    }
    /**
    - Decodes raw bytes into a type-erased global variable using a registered type identifier.
    - @param typeId Registered type name identifying the expected format.
    - @param bytes Raw byte span containing the encoded value.
    - @return Decoded value wrapped in std::any, or an empty std::any if the type ID is unknown.
    */
    std::any GlobalVariableCodec::decode(std::string_view typeId, std::span<const u8> bytes) const{

        auto it = decoders.find(std::string{typeId});

        if (it == decoders.end()) return {};

        return it->second(bytes);
    }
    /**
    - Encodes all currently registered entries in a SharedData store.
    - Entries whose types are not registered with the codec are skipped.
    - @param data Shared data container holding global variables.
    - @return Map of variable keys to their serialized representations.
    */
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