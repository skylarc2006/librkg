#ifndef RKG_NOSE_HPP
#define RKG_NOSE_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Mii nose styles
enum class NoseType {
    Normal = 0x01,
    Rounded = 0x0A,
    Dot = 0x02,
    Arrow = 0x03,
    Roman = 0x06,
    Triangle = 0x00,
    Button = 0x05,
    RoundedInverted = 0x04,
    Potato = 0x08,
    Grecian = 0x09,
    Snub = 0x07,
    Aquiline = 0x0B,
};

[[nodiscard]] constexpr std::uint8_t toByte(const NoseType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<NoseType> noseTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x0B) {
        return std::nullopt;
    }
    return static_cast<NoseType>(byte);
}

/// @brief A Mii's nose style, size, and vertical position
class Nose {
public:
    enum class Error {
        TypeInvalid,
        SizeInvalid,
        YInvalid,
    };

    static constexpr std::uint16_t kMaxSize{8};
    static constexpr std::uint16_t kMaxY{18};

private:
    std::uint16_t m_y{9};
    std::uint16_t m_size{4};
    NoseType m_noseType{NoseType::Normal};

    constexpr Nose(std::uint16_t y, std::uint16_t size, NoseType noseType);

public:
    constexpr Nose() = default;

    [[nodiscard]] static constexpr std::variant<Nose, Error> create(std::uint16_t y,
            std::uint16_t size, NoseType noseType);

    /// @brief Reads a nose from its 2 bytes in Mii data (offset 0x2C-0x2D).
    [[nodiscard]] static constexpr std::variant<Nose, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr std::uint16_t y() const {
        return m_y;
    }
    [[nodiscard]] constexpr std::uint16_t size() const {
        return m_size;
    }
    [[nodiscard]] constexpr NoseType noseType() const {
        return m_noseType;
    }

    constexpr std::variant<std::monostate, Error> setY(std::uint16_t y);
    constexpr std::variant<std::monostate, Error> setSize(std::uint16_t size);
    constexpr void setNoseType(const NoseType noseType) {
        m_noseType = noseType;
    }

    constexpr bool operator==(const Nose &other) const {
        return m_y == other.m_y && m_size == other.m_size && m_noseType == other.m_noseType;
    }
    constexpr bool operator!=(const Nose &other) const {
        return !(*this == other);
    }
};

constexpr Nose::Nose(const std::uint16_t y, const std::uint16_t size, const NoseType noseType)
    : m_y{y}, m_size{size}, m_noseType{noseType} {}

constexpr std::variant<Nose, Nose::Error> Nose::create(const std::uint16_t y,
        const std::uint16_t size, const NoseType noseType) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    return Nose{y, size, noseType};
}

constexpr std::variant<Nose, Nose::Error> Nose::fromBytes(const ByteSpan bytes) {
    const auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};

    const auto noseType{noseTypeFromByte(static_cast<std::uint8_t>(handler.copyByte(0) >> 4))};
    if (!noseType) {
        return Error::TypeInvalid;
    }
    const auto size{static_cast<std::uint16_t>(handler.copyByte(0) & 0x0F)};
    const auto y{static_cast<std::uint16_t>(handler.copyByte(1) >> 3)};

    return create(y, size, *noseType);
}

constexpr std::array<std::uint8_t, 2> Nose::toBytes() const {
    return {static_cast<std::uint8_t>((toByte(m_noseType) << 4) | m_size),
            static_cast<std::uint8_t>(m_y << 3)};
}

constexpr std::variant<std::monostate, Nose::Error> Nose::setY(const std::uint16_t y) {
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    m_y = y;
    return {};
}

constexpr std::variant<std::monostate, Nose::Error> Nose::setSize(const std::uint16_t size) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    m_size = size;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_NOSE_HPP
