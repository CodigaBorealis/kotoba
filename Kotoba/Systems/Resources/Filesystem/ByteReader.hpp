#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include <cstdint>
#include <cstring>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace Kotoba{

    class ByteReader{

        public:

        explicit ByteReader(std::span<const u8> buf, usize offset)
            :
            buf(std::move(buf)),
            offset(offset)
            {}

        [[nodiscard]] bool readU8(u8& out) noexcept{

            if(remaining() < 1) return false;
            
            out = buf[offset++];

            return true;
        }

        [[nodiscard]] bool readU32LE(u32& out) noexcept{

            if (remaining() < 4) return false;

            out = static_cast<u32>(buf[offset])
                | (static_cast<u32>(buf[offset + 1]) << 8)
                | (static_cast<u32>(buf[offset + 2]) << 16)
                | (static_cast<u32>(buf[offset + 3]) << 24);

            offset += 4;

            return true;
        }

        [[nodiscard]] bool readU64LE(u64& out) noexcept{

            if(remaining() < 8) return false;

            u64 val = 0;

            for(int shift = 0; shift < 64; shift += 8){

                val |= (static_cast<u64>(buf[offset + static_cast<size_t>(shift / 8)]) << shift);
            }

            offset += 8;

            out = val;

            return true;
        }

        [[nodiscard]] bool readBytes(size_t count, std::vector<u8>& out){
            
            if(remaining() < count) return false;

            out.assign(buf.begin() + static_cast<std::ptrdiff_t>(offset), buf.begin() + static_cast<std::ptrdiff_t>(offset + count));

            offset += count;

            return true;
        }

        [[nodiscard]] bool readString(std::string& out){

            u32 len = 0;

            if(!readU32LE(len)) return false;

            if(remaining() < len) return false;

            out.assign(reinterpret_cast<const char*>(buf.data() + offset), len);

            offset += len;

            return true;
        }

        [[nodiscard]] usize remaining() const noexcept{

                return offset <= buf.size() ? buf.size() - offset : 0;
        }
        
        private:

        std::span<const u8> buf{};
        usize offset{};
    };
}