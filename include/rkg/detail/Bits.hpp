#ifndef RKG_BITS_HPP
#define RKG_BITS_HPP

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>

namespace rkg::detail {

/// @brief Writes `bitWidth` bits of `value` into `buffer`, starting `bitOffset` bits past
/// `byteOffset` bytes from the start of the buffer, in big-endian bit order.
///
/// The described range must lie within the buffer.
constexpr void writeBits(std::uint8_t *buffer, const std::size_t byteOffset,
        const std::size_t bitOffset, const std::size_t bitWidth, const std::uint64_t value) {
    const std::size_t bytesNeeded{(bitOffset + bitWidth + 7) / 8};
    std::uint64_t chunk{};

    for (std::size_t i{}; i < bytesNeeded; ++i) {
        chunk = (chunk << 8) | buffer[byteOffset + i];
    }

    const std::size_t shift{bytesNeeded * 8 - bitOffset - bitWidth};
    const std::uint64_t mask{((std::uint64_t{1} << bitWidth) - 1) << shift};

    chunk = (chunk & ~mask) | ((value << shift) & mask);

    for (std::size_t i{bytesNeeded}; i-- > 0;) {
        buffer[byteOffset + i] = static_cast<std::uint8_t>(chunk & 0xFF);
        chunk >>= 8;
    }
}

/// @brief Reads a big-endian unsigned integer of type T from `bytes`.
template <typename T>
constexpr T readBigEndian(const std::uint8_t *bytes) {
    std::uint64_t value{};
    for (std::size_t i{}; i < sizeof(T); ++i) {
        value = (value << 8) | bytes[i];
    }
    return static_cast<T>(value);
}

/// @brief Writes `value` to `bytes` as a big-endian unsigned integer.
template <typename T>
constexpr void writeBigEndian(std::uint8_t *bytes, const T value) {
    auto remaining{static_cast<std::uint64_t>(value)};
    for (std::size_t i{sizeof(T)}; i-- > 0;) {
        bytes[i] = static_cast<std::uint8_t>(remaining & 0xFF);
        remaining >>= 8;
    }
}

/// @brief Reinterprets 4 big-endian bytes as an IEEE 754 single-precision float.
inline float floatFromBigEndian(const std::uint8_t *bytes) {
    const auto bits{readBigEndian<std::uint32_t>(bytes)};
    float value{};
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

/// @brief Converts a floating point value to an integer, mapping NaN to 0.
template <typename T>
T integerCast(const double value) {
    static_assert(std::is_integral_v<T>);
    if (std::isnan(value)) {
        return 0;
    }
    if (value <= static_cast<double>(std::numeric_limits<T>::min())) {
        return std::numeric_limits<T>::min();
    }
    if (value >= static_cast<double>(std::numeric_limits<T>::max())) {
        return std::numeric_limits<T>::max();
    }
    return static_cast<T>(value);
}

} // namespace rkg::detail

#endif // RKG_BITS_HPP
