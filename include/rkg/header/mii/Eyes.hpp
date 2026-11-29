#ifndef RKG_EYES_HPP
#define RKG_EYES_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Mii eye colors
enum class EyeColor {
    Black = 0x00,
    Gray = 0x01,
    Brown = 0x02,
    Hazel = 0x03,
    Blue = 0x04,
    Green = 0x05,
};

[[nodiscard]] constexpr std::uint8_t toByte(const EyeColor value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<EyeColor> eyeColorFromByte(const std::uint8_t byte) {
    if (byte > 0x05) {
        return std::nullopt;
    }
    return static_cast<EyeColor>(byte);
}

/// @brief Mii eye styles
enum class EyeType {
    Normal = 0x02,
    NormalLash = 0x04,
    WhiteLash = 0x00,
    WhiteNoBottom = 0x08,
    OvalAngledWhite = 0x27,
    AngryWhite = 0x11,
    DotLashType1 = 0x01,
    Line = 0x1A,
    DotLine = 0x10,
    OvalWhite = 0x0F,
    RoundedWhite = 0x1B,
    NormalShadow = 0x14,
    CircleWhite = 0x21,
    Circle = 0x0B,
    CircleWhiteStroke = 0x13,
    NormalOvalNoBottom = 0x20,
    NormalOvalLarge = 0x09,
    NormalRoundedNoBottom = 0x0C,
    SmallLash = 0x17,
    Small = 0x22,
    TwoSmall = 0x15,
    NormalLongLash = 0x19,
    WhiteTwoLashes = 0x28,
    WhiteThreeLashes = 0x23,
    DotAngry = 0x05,
    DotAngled = 0x29,
    Oval = 0x0D,
    SmallWhite = 0x24,
    WhiteAngledNoBottom = 0x25,
    WhiteAngledNoLeft = 0x06,
    SmallWhiteTwoLashes = 0x18,
    LeafWhiteLash = 0x1E,
    WhiteLargeNoBottom = 0x1F,
    Dot = 0x12,
    DotLashType2 = 0x1C,
    DotThreeLashes = 0x2E,
    WhiteOvalTop = 0x07,
    WhiteOvalBottom = 0x2C,
    WhiteOvalBottomFlat = 0x26,
    WhiteOvalTwoLashes = 0x2A,
    WhiteOvalThreeLashes = 0x2D,
    WhiteOvalNoBottomTwoLashes = 0x1D,
    DotWhite = 0x03,
    WhiteOvalTopFlat = 0x2B,
    WhiteThinLeaf = 0x16,
    StarThreeLashes = 0x0A,
    LineTwoLashes = 0x0E,
    CrowsFeet = 0x2F,
};

[[nodiscard]] constexpr std::uint8_t toByte(const EyeType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<EyeType> eyeTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x2F) {
        return std::nullopt;
    }
    return static_cast<EyeType>(byte);
}

/// @brief A Mii's eye style, color, size, rotation, and position
class Eyes {
public:
    enum class Error {
        TypeInvalid,
        ColorInvalid,
        RotationInvalid,
        SizeInvalid,
        YInvalid,
        XInvalid,
    };

    static constexpr std::uint16_t kMaxRotation{7};
    static constexpr std::uint16_t kMaxSize{7};
    static constexpr std::uint16_t kMaxX{12};
    static constexpr std::uint16_t kMaxY{18};

private:
    std::uint16_t m_rotation{4};
    std::uint16_t m_size{4};
    std::uint16_t m_x{2};
    std::uint16_t m_y{12};
    EyeColor m_eyeColor{EyeColor::Black};
    EyeType m_eyeType{EyeType::Normal};

    constexpr Eyes(std::uint16_t rotation, std::uint16_t size, std::uint16_t x, std::uint16_t y,
            EyeColor eyeColor, EyeType eyeType);

public:
    constexpr Eyes() = default;

    [[nodiscard]] static constexpr std::variant<Eyes, Error> create(std::uint16_t rotation,
            std::uint16_t size, std::uint16_t x, std::uint16_t y, EyeColor eyeColor,
            EyeType eyeType);

    /// @brief Reads eyes from their 4 bytes in Mii data (offset 0x28-0x2B)
    [[nodiscard]] static constexpr std::variant<Eyes, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 4> toBytes() const;

    [[nodiscard]] constexpr std::uint16_t rotation() const {
        return m_rotation;
    }
    [[nodiscard]] constexpr std::uint16_t size() const {
        return m_size;
    }
    [[nodiscard]] constexpr std::uint16_t x() const {
        return m_x;
    }
    [[nodiscard]] constexpr std::uint16_t y() const {
        return m_y;
    }
    [[nodiscard]] constexpr EyeColor eyeColor() const {
        return m_eyeColor;
    }
    [[nodiscard]] constexpr EyeType eyeType() const {
        return m_eyeType;
    }

    constexpr std::variant<std::monostate, Error> setRotation(std::uint16_t rotation);
    constexpr std::variant<std::monostate, Error> setSize(std::uint16_t size);
    constexpr std::variant<std::monostate, Error> setX(std::uint16_t x);
    constexpr std::variant<std::monostate, Error> setY(std::uint16_t y);
    constexpr void setEyeColor(const EyeColor eyeColor) {
        m_eyeColor = eyeColor;
    }
    constexpr void setEyeType(const EyeType eyeType) {
        m_eyeType = eyeType;
    }

    constexpr bool operator==(const Eyes &other) const {
        return m_rotation == other.m_rotation && m_size == other.m_size && m_x == other.m_x &&
                m_y == other.m_y && m_eyeColor == other.m_eyeColor && m_eyeType == other.m_eyeType;
    }
    constexpr bool operator!=(const Eyes &other) const {
        return !(*this == other);
    }
};

constexpr Eyes::Eyes(const std::uint16_t rotation, const std::uint16_t size, const std::uint16_t x,
        const std::uint16_t y, const EyeColor eyeColor, const EyeType eyeType)
    : m_rotation{rotation}, m_size{size}, m_x{x}, m_y{y}, m_eyeColor{eyeColor}, m_eyeType{eyeType} {
}

constexpr std::variant<Eyes, Eyes::Error> Eyes::create(const std::uint16_t rotation,
        const std::uint16_t size, const std::uint16_t x, const std::uint16_t y,
        const EyeColor eyeColor, const EyeType eyeType) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    if (rotation > kMaxRotation) {
        return Error::RotationInvalid;
    }
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    if (x > kMaxX) {
        return Error::XInvalid;
    }
    return Eyes{rotation, size, x, y, eyeColor, eyeType};
}

constexpr std::variant<Eyes, Eyes::Error> Eyes::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(4))};

    const auto eyeType{eyeTypeFromByte(static_cast<std::uint8_t>(handler.copyByte(0) >> 2))};
    if (!eyeType) {
        return Error::TypeInvalid;
    }
    const auto eyeColor{eyeColorFromByte(static_cast<std::uint8_t>(handler.copyByte(2) >> 5))};
    if (!eyeColor) {
        return Error::ColorInvalid;
    }
    const auto y{static_cast<std::uint16_t>(handler.copyByte(1) & 0x1F)};
    handler.shiftRight(5);
    const auto rotation{static_cast<std::uint16_t>(handler.copyByte(1) & 0x07)};
    const auto x{static_cast<std::uint16_t>(handler.copyByte(3) & 0x0F)};
    const auto size{static_cast<std::uint16_t>((handler.copyByte(3) >> 4) & 0x07)};

    return create(rotation, size, x, y, *eyeColor, *eyeType);
}

constexpr std::array<std::uint8_t, 4> Eyes::toBytes() const {
    const std::uint8_t eyeType{toByte(m_eyeType)};
    const std::uint8_t eyeColor{toByte(m_eyeColor)};
    return {static_cast<std::uint8_t>((eyeType << 2) | (m_rotation >> 3)),
            static_cast<std::uint8_t>((m_rotation << 5) | m_y),
            static_cast<std::uint8_t>((eyeColor << 5) | (m_size << 1) | (m_x >> 3)),
            static_cast<std::uint8_t>((m_x & 0x07) << 5)};
}

constexpr std::variant<std::monostate, Eyes::Error> Eyes::setRotation(
        const std::uint16_t rotation) {
    if (rotation > kMaxRotation) {
        return Error::RotationInvalid;
    }
    m_rotation = rotation;
    return {};
}

constexpr std::variant<std::monostate, Eyes::Error> Eyes::setSize(const std::uint16_t size) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    m_size = size;
    return {};
}

constexpr std::variant<std::monostate, Eyes::Error> Eyes::setX(const std::uint16_t x) {
    if (x > kMaxX) {
        return Error::XInvalid;
    }
    m_x = x;
    return {};
}

constexpr std::variant<std::monostate, Eyes::Error> Eyes::setY(const std::uint16_t y) {
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    m_y = y;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_EYES_HPP
