#ifndef RKG_FAVORITE_COLOR_HPP
#define RKG_FAVORITE_COLOR_HPP

#include <cstdint>
#include <optional>

namespace rkg::header::mii {

/// @brief A Mii's favorite color, which also sets its outfit color
enum class FavoriteColor {
    Red = 0x00,
    Orange = 0x01,
    Yellow = 0x02,
    LimeGreen = 0x03,
    ForestGreen = 0x04,
    RoyalBlue = 0x05,
    SkyBlue = 0x06,
    Pink = 0x07,
    Purple = 0x08,
    Brown = 0x09,
    White = 0x0A,
    Black = 0x0B,
};

[[nodiscard]] constexpr std::uint8_t toByte(const FavoriteColor value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<FavoriteColor> favoriteColorFromByte(
        const std::uint8_t byte) {
    if (byte > 0x0B) {
        return std::nullopt;
    }
    return static_cast<FavoriteColor>(byte);
}

} // namespace rkg::header::mii

#endif // RKG_FAVORITE_COLOR_HPP
