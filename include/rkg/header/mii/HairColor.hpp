#ifndef RKG_HAIR_COLOR_HPP
#define RKG_HAIR_COLOR_HPP

#include <cstdint>
#include <optional>

namespace rkg::header::mii {

/// @brief Hair colors, shared by hair, eyebrows, and facial hair
enum class HairColor {
    Black = 0x00,
    Chocolate = 0x01,
    PhilippineBrown = 0x02,
    Walnut = 0x03,
    Gray = 0x04,
    Pineapple = 0x05,
    Grizzly = 0x06,
    Blond = 0x07,
};

[[nodiscard]] constexpr std::uint8_t toByte(const HairColor value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<HairColor> hairColorFromByte(const std::uint8_t byte) {
    if (byte > 0x07) {
        return std::nullopt;
    }
    return static_cast<HairColor>(byte);
}

} // namespace rkg::header::mii

#endif // RKG_HAIR_COLOR_HPP
