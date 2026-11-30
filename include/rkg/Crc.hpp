#ifndef RKG_CRC_HPP
#define RKG_CRC_HPP

#include <array>
#include <cstdint>
#include <rkg/ByteSpan.hpp>

namespace rkg {

/// @brief Calculates the CRC-16 (CCITT XModem variant) of the given data
[[nodiscard]] constexpr std::uint16_t crc16(const ByteSpan data) {
    constexpr std::uint16_t kPolynomial{0x1021};
    std::uint16_t crc{0x0000};

    for (const std::uint8_t byte : data) {
        crc ^= static_cast<std::uint16_t>(byte << 8);

        for (int bit{}; bit < 8; ++bit) {
            if ((crc & 0x8000) != 0) {
                crc = static_cast<std::uint16_t>((crc << 1) ^ kPolynomial);
            } else {
                crc = static_cast<std::uint16_t>(crc << 1);
            }
        }
    }

    return crc;
}

namespace detail {

constexpr std::array<std::uint32_t, 256> makeCrc32Table() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t n{}; n < 256; ++n) {
        std::uint32_t c{n};
        for (int bit{}; bit < 8; ++bit) {
            if ((c & 1) != 0) {
                c = 0xEDB88320 ^ (c >> 1);
            } else {
                c >>= 1;
            }
        }
        table[n] = c;
    }
    return table;
}

inline constexpr std::array<std::uint32_t, 256> kCrc32Table{makeCrc32Table()};

} // namespace detail

/// @brief Calculates the standard CRC-32 of the given data
[[nodiscard]] constexpr std::uint32_t crc32(const ByteSpan data) {
    std::uint32_t crc{0xFFFFFFFF};

    for (const std::uint8_t byte : data) {
        crc = (crc >> 8) ^ detail::kCrc32Table[(crc ^ byte) & 0xFF];
    }

    return crc ^ 0xFFFFFFFF;
}

} // namespace rkg

#endif // RKG_CRC_HPP
