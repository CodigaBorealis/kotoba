#pragma once
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Persistency/Types.hpp"
#include <bit>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>
#include <span>

namespace Kotoba{

    class SaveSlotEncoder{

        public:

        [[nodiscard]] std::optional<std::vector<u8>> encode(const SaveSlotData& slot) const;
        [[nodiscard]] std::optional<SaveSlotData> decode(std::span<const u8> fileBytes) const;

        private:

        static void writeU32LE(std::vector<u8>& out, u32 value);
        static void writeU64LE(std::vector<u8>& out, u64 value);
        static void writeBytes(std::vector<u8>& out, const u8* ptr, size_t count);
        static void writeString(std::vector<u8>& out, std::string_view str);
    };
}