#ifndef RKG_BYTE_HANDLER_HPP
#define RKG_BYTE_HANDLER_HPP

#include <cstdint>
#include <rkg/ByteSpan.hpp>

namespace rkg::detail {

/// @brief Internal helper for reading packed bit fields.
///
/// Holds up to 4 bytes as a big-endian dword, left-aligned so that the first byte occupies the
/// most significant 8 bits.
class ByteHandler {
    std::uint32_t m_dword{};

    explicit constexpr ByteHandler(const std::uint32_t dword) : m_dword{dword} {}

public:
    /// @brief Loads up to 4 bytes; any further bytes are ignored.
    [[nodiscard]] static constexpr ByteHandler fromBytes(const ByteSpan bytes) {
        std::uint32_t dword{};
        for (std::size_t i{}; i < 4; ++i) {
            dword <<= 8;
            if (i < bytes.size()) {
                dword |= bytes[i];
            }
        }
        return ByteHandler{dword};
    }

    [[nodiscard]] static constexpr ByteHandler fromByte(const std::uint8_t byte) {
        return ByteHandler{static_cast<std::uint32_t>(byte) << 24};
    }

    [[nodiscard]] constexpr std::uint32_t copyDword() const {
        return m_dword;
    }

    /// @brief Returns the 16-bit word at the given index, counting from the most significant word.
    [[nodiscard]] constexpr std::uint16_t copyWord(const std::size_t index) const {
        if (index > 1) {
            return 0;
        }
        return static_cast<std::uint16_t>(m_dword >> (16 * (1 - index)));
    }

    /// @brief Returns the byte at the given index, counting from the most significant byte.
    [[nodiscard]] constexpr std::uint8_t copyByte(const std::size_t index) const {
        if (index > 3) {
            return 0;
        }
        return static_cast<std::uint8_t>(m_dword >> (8 * (3 - index)));
    }

    constexpr void shiftRight(const unsigned int distance) {
        m_dword >>= distance;
    }

    constexpr void shiftLeft(const unsigned int distance) {
        m_dword <<= distance;
    }

    /// @brief Reads bit `bit % 8` (counting from the right) of byte `bit / 8` (counting from the
    /// most significant byte).
    [[nodiscard]] constexpr bool readBool(const unsigned int bit) const {
        if (bit >= 32) {
            return false;
        }
        return (m_dword & (1U << ((bit % 8) + 8 * (3 - bit / 8)))) != 0;
    }
};

} // namespace rkg::detail

#endif // RKG_BYTE_HANDLER_HPP
