#ifndef RKG_REGION_HPP
#define RKG_REGION_HPP

#include <cstdint>
#include <ostream>
#include <string_view>

namespace rkg::footer::ctgp {

/// @brief A disc region, as encoded by the game's region byte in the CTGP footer.
enum class Region {
    /// @brief NTSC-U (North America); region byte 'E'.
    NtscU,
    /// @brief PAL (Europe/Australia); region byte 'P'.
    Pal,
    /// @brief NTSC-J (Japan); region byte 'J'.
    NtscJ,
    /// @brief The region byte did not match any known disc region.
    Unknown,
};

/// @brief Converts a raw region byte into a Region; unrecognized bytes become Region::Unknown.
[[nodiscard]] constexpr Region regionFromByte(const std::uint8_t byte) {
    switch (byte) {
    case 'E':
        return Region::NtscU;
    case 'P':
        return Region::Pal;
    case 'J':
        return Region::NtscJ;
    default:
        return Region::Unknown;
    }
}

/// @brief Returns the raw region byte of a Region; Region::Unknown becomes 0.
[[nodiscard]] constexpr std::uint8_t toByte(const Region region) {
    switch (region) {
    case Region::NtscU:
        return 'E';
    case Region::Pal:
        return 'P';
    case Region::NtscJ:
        return 'J';
    case Region::Unknown:
        return 0;
    }
    return 0;
}

[[nodiscard]] constexpr std::string_view toString(const Region region) {
    switch (region) {
    case Region::NtscU:
        return "NTSC-U";
    case Region::Pal:
        return "PAL";
    case Region::NtscJ:
        return "NTSC-J";
    case Region::Unknown:
        return "Unknown";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const Region region) {
    return out << toString(region);
}

} // namespace rkg::footer::ctgp

#endif // RKG_REGION_HPP
