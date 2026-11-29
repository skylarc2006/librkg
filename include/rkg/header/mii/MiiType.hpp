#ifndef RKG_MII_TYPE_HPP
#define RKG_MII_TYPE_HPP

#include <cstdint>
#include <optional>
#include <ostream>
#include <string_view>

namespace rkg::header::mii {

/// @brief Whether a Mii is a normal, foreign, or special Mii
enum class MiiType {
    Normal = 0x04,
    Foreign = 0x06,
    Special = 0x02,
};

[[nodiscard]] constexpr std::uint8_t toByte(const MiiType miiType) {
    return static_cast<std::uint8_t>(miiType);
}

/// @brief Converts the top 3 bits of a Mii ID into a MiiType
[[nodiscard]] constexpr std::optional<MiiType> miiTypeFromByte(const std::uint8_t byte) {
    if (byte >= 0x08) {
        return std::nullopt;
    }
    if (byte == 0x06) {
        return MiiType::Foreign;
    }
    if ((byte & 0x05) == 0) {
        return MiiType::Special;
    }
    if (byte <= 0x07) {
        return MiiType::Normal;
    }
    return std::nullopt;
}

} // namespace rkg::header::mii

#endif // RKG_MII_TYPE_HPP
