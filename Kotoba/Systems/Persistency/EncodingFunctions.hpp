#pragma once
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include <cstring>
#include <span>
#include <vector>

namespace Kotoba::Persistence{
    /**
    - Appends a single byte to the output buffer.
    - @param out Target byte buffer.
    - @param value Byte to append.
    */
    inline void appendU8(std::vector<u8>& out, u8 value){

        out.push_back(value);
    }
    /**
    - Appends a 32-bit unsigned integer in little-endian byte order.
    - @param out Target byte buffer.
    - @param v 32-bit unsigned value to encode.
    */
    inline void appendU32LE(std::vector<u8>& out, u32 v){

        out.push_back(static_cast<u8>(v & 0xFFu));
        out.push_back(static_cast<u8>((v >> 8) & 0xFFu));
        out.push_back(static_cast<u8>((v >> 16) & 0xFFu));
        out.push_back(static_cast<u8>((v >> 24) & 0xFFu));
    }
    /**
    - Appends a 64-bit unsigned integer in little-endian byte order.
    - @param out Target byte buffer.
    - @param v 64-bit unsigned value to encode.
    */
    inline void appendU64LE(std::vector<u8>& out, u64 v){

        for(i32 shift = 0; shift < 64; shift += 8){

        out.push_back(static_cast<u8>((v >> shift) & 0xFFu));

        }
    }
    /**
    - Appends a 1-, 4-, or 8-byte trivially copyable value in little-endian order.
    - @param out Target byte buffer.
    - @param value Value to serialize.
    */
    template<typename TrivialT>

    inline void appendTrivialLE(std::vector<u8>& out, TrivialT value){

        if constexpr(sizeof(TrivialT) == 1){

            u8 raw = 0;

            std::memcpy(&raw, &value, 1);

            appendU8(out, raw);

        }else if constexpr (sizeof(TrivialT) == 4){
        
            u32 raw = 0;

            std::memcpy(&raw, &value, 4);

            appendU32LE(out, raw);

        }else if constexpr(sizeof(TrivialT) == 8){

            u64 raw = 0;

            std::memcpy(&raw, &value, 8);
            appendU64LE(out, raw);

        }
    }
    /**
    - Reads a 1-, 4-, or 8-byte primitive value from a little-endian byte span.
    - @param bytes Input byte span containing the encoded value.
    - @return Decoded primitive value of type TrivialT.
    - @throws SerializationException If the byte span is smaller than sizeof(TrivialT).
    */
    template <typename TrivialT>

    inline TrivialT readTrivialLE(std::span<const u8> bytes){

        if(bytes.size() < sizeof(TrivialT)) throw Kotoba::SerializationException("Unexpected end of buffer while decoding primitive", ErrorCode::BufferCorruption);
        
        if constexpr (sizeof(TrivialT) == 1){

            TrivialT out{};
            std::memcpy(&out, bytes.data(), 1);
            return out;

        }else if constexpr (sizeof(TrivialT) == 4){

            u32 raw = static_cast<u32>(bytes[0]) | (static_cast<u32>(bytes[1]) << 8) | (static_cast<u32>(bytes[2]) << 16) | (static_cast<u32>(bytes[3]) << 24);
            
            TrivialT out{};

            std::memcpy(&out, &raw, 4);

            return out;

        }else if constexpr (sizeof(TrivialT) == 8){

            u64 raw = 0;

            for (i32 x = 0; x < 8; ++x){

                raw |= (static_cast<u64>(bytes[x]) << (x * 8));
            }

            TrivialT out{};

            std::memcpy(&out, &raw, 8);

            return out;
        }
    }
    /**
    - Encodes a boolean value as a single byte (`1` for true, `0` for false).
    - @param value Boolean value to serialize.
    - @return SerializedValue tagged with type ID `"bool"`.
    */
    inline SerializedValue encodeBool(bool value){

        return SerializedValue{

            .typeID = "bool",
            .data = { static_cast<u8>(value ? 1u : 0u) }
        };
    }
    /**
    - Decodes a boolean value from a non-empty byte span.
    - @param bytes Input byte span containing the encoded boolean.
    - @return True if the first byte is non-zero, false otherwise.
    - @throws SerializationException If bytes is empty.
    */
    inline bool decodeBool(std::span<const u8> bytes){

        if (bytes.empty()) throw Kotoba::SerializationException("Empty buffer for bool", ErrorCode::MissingValue);

        return bytes[0] != 0u;
    }
    /**
    - Encodes a trivially copyable value into a SerializedValue entry.
    - @param typeId Type identifier assigned to the serialized entry.
    - @param value Value to encode.
    - @return SerializedValue containing the little-endian encoded bytes.
    */
    template <typename T>

    inline SerializedValue encodeTrivial(std::string typeId, T value){

        SerializedValue out{.typeID = std::move(typeId), .data = {}};

        out.data.reserve(sizeof(T));

        appendTrivialLE(out.data, &value);

        return out;
    }
    /**
    - Encodes a string-like container prefixed by its 32-bit element count.
    - @param typeId Type identifier assigned to the serialized entry.
    - @param string String or character sequence to serialize.
    - @return SerializedValue containing the length prefix and element bytes.
    */
    template <typename StringT>

    inline SerializedValue encodeString(std::string typeId, const StringT& string){

        using CharT = typename StringT::value_type;

        SerializedValue out{.typeID = std::move(typeId), .data = {}};

        appendU32LE(out.data, static_cast<u32>(string.size()));

        for(CharT ch : string){

            appendTrivialLE(out.data, ch);
        }

        return out;
    }
    /**
    - Decodes a length-prefixed string-like container from a byte span.
    - @param bytes Input byte span starting with a 32-bit element count.
    - @return Reconstructed string container.
    */
    template <typename StringT>

    inline StringT decodeString(std::span<const u8> bytes){

        using CharT = typename StringT::value_type;

        const u32 count = readTrivialLE<u32>(bytes);

        usize offset = sizeof(u32);

        StringT out{};

        out.reserve(count);

        for(u32 x = 0; x < count; ++x){

            out.push_back(readTrivialLE<CharT>(bytes.subspan(offset)));

            offset += sizeof(CharT);
        }

        return out;
    }
    /**
    - Encodes a vector of trivially copyable elements prefixed by its element count.
    - @param typeId Type identifier assigned to the serialized entry.
    - @param vec Vector of elements to serialize.
    - @return SerializedValue containing the count prefix and encoded elements.
    */
    template <typename ElemT>

    inline SerializedValue encodeVector(std::string typeId, const std::vector<ElemT>& vec){

        SerializedValue out{.typeID = std::move(typeId), .data = {}};

        appendU32LE(out.data, static_cast<u32>(vec.size()));

        for(const ElemT& item : vec){

            appendTrivialLE(out.data, item);
        }

        return out;
    }
    /**
    - Decodes a length-prefixed vector of elements from a byte span.
    - @param bytes Input byte span starting with a 32-bit element count.
    - @return Reconstructed vector of ElemT elements.
    */
    template <typename ElemT>

    inline std::vector<ElemT> decodeVector(std::span<const u8> bytes){

        const u32 count = readTrivialLE<u32>(bytes);

        usize offset = sizeof(u32);

        std::vector<ElemT> out{};

        out.reserve(count);

        for(u32 x = 0; x < count; ++x){

            out.push_back(readTrivialLE<ElemT>(bytes.subspan(offset)));

            offset += sizeof(ElemT);
        }

        return out;
    }
    /**
    - Encodes a fixed-size std::array prefixed by its element count.
    - @param typeId Type identifier assigned to the serialized entry.
    - @param array Fixed-size array to serialize.
    - @return SerializedValue containing the count prefix and encoded elements.
        */
    template <typename ElemT, usize N>

    inline SerializedValue encodeArray(std::string typeId, const std::array<ElemT, N>& array){

        SerializedValue out{.typeID = std::move(typeId), .data = {}};

        appendU32LE(out.data, static_cast<u32>(N));

        for(const ElemT& item : array){

            appendTrivialLE(out.data, item);
        }

        return out;
    }
    /**
    - Decodes a fixed-size std::array from a byte span and validates its element count.
    - @param bytes Input byte span starting with a 32-bit element count.
    - @return Reconstructed std::array of size N.
    - @throws SerializationException If the encoded element count does not match N.
    */
    template <typename ElemT, usize N>

    inline std::array<ElemT, N> decodeArray(std::span<const u8> bytes){

        const u32 count = readTrivialLE<u32>(bytes);

        if(count != N) throw Kotoba::SerializationException("Array size mismatch during decode", ErrorCode::UnexpectedValue);

        usize offset = sizeof(u32);

        std::array<ElemT, N> out{};

        for(usize X = 0; X < N; ++X){

            out[X] = readTrivialLE<ElemT>(bytes.subspan(offset));

            offset += sizeof(ElemT);

        }
        
        return out;
    }    
}