#ifndef RKG_EYEBROWS_HPP
#define RKG_EYEBROWS_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/header/mii/HairColor.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Mii eyebrow styles
enum class EyebrowType {
    FlatAngledLarge = 0x06,
    LowArchRoundedThin = 0x00,
    SoftAngledLarge = 0x0C,
    MediumArchRoundedThin = 0x01,
    RoundedMedium = 0x09,
    LowArchMedium = 0x13,
    RoundedThin = 0x07,
    UpThin = 0x15,
    MediumArchRoundedMedium = 0x08,
    RoundedLarge = 0x11,
    UpLarge = 0x05,
    FlatAngledLargeInverted = 0x04,
    MediumArchFlat = 0x0B,
    AngledThin = 0x0A,
    HorizontalLarge = 0x02,
    HighArchFlat = 0x03,
    Flat = 0x0E,
    MediumArchLarge = 0x14,
    LowArchThin = 0x0F,
    RoundedThinInverted = 0x0D,
    HighArchLarge = 0x16,
    Hairy = 0x12,
    Dotted = 0x10,
    None = 0x17,
};

[[nodiscard]] constexpr std::uint8_t toByte(const EyebrowType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<EyebrowType> eyebrowTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x17) {
        return std::nullopt;
    }
    return static_cast<EyebrowType>(byte);
}

/// @brief A Mii's eyebrow style, color, size, rotation, and position
class Eyebrows {
public:
    enum class Error {
        TypeInvalid,
        ColorInvalid,
        RotationInvalid,
        SizeInvalid,
        YInvalid,
        XInvalid,
    };

    static constexpr std::uint16_t kMaxRotation{11};
    static constexpr std::uint16_t kMaxSize{8};
    static constexpr std::uint16_t kMaxX{12};
    static constexpr std::uint16_t kMinY{3};
    static constexpr std::uint16_t kMaxY{18};

private:
    std::uint16_t m_rotation{6};
    std::uint16_t m_size{4};
    std::uint16_t m_x{2};
    std::uint16_t m_y{10};
    HairColor m_eyebrowColor{HairColor::Black};
    EyebrowType m_eyebrowType{EyebrowType::FlatAngledLarge};

    constexpr Eyebrows(std::uint16_t rotation, std::uint16_t size, std::uint16_t x, std::uint16_t y,
            HairColor eyebrowColor, EyebrowType eyebrowType);

public:
    constexpr Eyebrows() = default;

    [[nodiscard]] static constexpr std::variant<Eyebrows, Error> create(std::uint16_t rotation,
            std::uint16_t size, std::uint16_t x, std::uint16_t y, HairColor eyebrowColor,
            EyebrowType eyebrowType);

    /// @brief Reads eyebrows from their 4 bytes in Mii data (offset 0x24-0x27).
    [[nodiscard]] static constexpr std::variant<Eyebrows, Error> fromBytes(ByteSpan bytes);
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
    [[nodiscard]] constexpr HairColor eyebrowColor() const {
        return m_eyebrowColor;
    }
    [[nodiscard]] constexpr EyebrowType eyebrowType() const {
        return m_eyebrowType;
    }

    constexpr std::variant<std::monostate, Error> setRotation(std::uint16_t rotation);
    constexpr std::variant<std::monostate, Error> setSize(std::uint16_t size);
    constexpr std::variant<std::monostate, Error> setX(std::uint16_t x);
    constexpr std::variant<std::monostate, Error> setY(std::uint16_t y);
    constexpr void setEyebrowColor(const HairColor eyebrowColor) {
        m_eyebrowColor = eyebrowColor;
    }
    constexpr void setEyebrowType(const EyebrowType eyebrowType) {
        m_eyebrowType = eyebrowType;
    }

    constexpr bool operator==(const Eyebrows &other) const {
        return m_rotation == other.m_rotation && m_size == other.m_size && m_x == other.m_x &&
                m_y == other.m_y && m_eyebrowColor == other.m_eyebrowColor &&
                m_eyebrowType == other.m_eyebrowType;
    }
    constexpr bool operator!=(const Eyebrows &other) const {
        return !(*this == other);
    }
};

constexpr Eyebrows::Eyebrows(const std::uint16_t rotation, const std::uint16_t size,
        const std::uint16_t x, const std::uint16_t y, const HairColor eyebrowColor,
        const EyebrowType eyebrowType)
    : m_rotation{rotation}, m_size{size}, m_x{x}, m_y{y}, m_eyebrowColor{eyebrowColor},
      m_eyebrowType{eyebrowType} {}

constexpr std::variant<Eyebrows, Eyebrows::Error> Eyebrows::create(const std::uint16_t rotation,
        const std::uint16_t size, const std::uint16_t x, const std::uint16_t y,
        const HairColor eyebrowColor, const EyebrowType eyebrowType) {
    if (rotation > kMaxRotation) {
        return Error::RotationInvalid;
    }
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    if (x > kMaxX) {
        return Error::XInvalid;
    }
    if (y < kMinY || y > kMaxY) {
        return Error::YInvalid;
    }
    return Eyebrows{rotation, size, x, y, eyebrowColor, eyebrowType};
}

constexpr std::variant<Eyebrows, Eyebrows::Error> Eyebrows::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(4))};

    const auto x{static_cast<std::uint16_t>(handler.copyByte(3) & 0x0F)};
    const auto eyebrowType{
            eyebrowTypeFromByte(static_cast<std::uint8_t>(handler.copyByte(0) >> 3))};
    if (!eyebrowType) {
        return Error::TypeInvalid;
    }
    const auto eyebrowColor{hairColorFromByte(static_cast<std::uint8_t>(handler.copyByte(2) >> 5))};
    if (!eyebrowColor) {
        return Error::ColorInvalid;
    }
    handler.shiftRight(1);
    const auto y{static_cast<std::uint16_t>(handler.copyByte(3) >> 3)};
    const auto size{static_cast<std::uint16_t>(handler.copyByte(2) & 0x0F)};
    handler.shiftRight(2);
    const auto rotation{static_cast<std::uint16_t>((handler.copyByte(1) >> 3) & 0x0F)};

    return create(rotation, size, x, y, *eyebrowColor, *eyebrowType);
}

constexpr std::array<std::uint8_t, 4> Eyebrows::toBytes() const {
    const std::uint8_t eyebrowType{toByte(m_eyebrowType)};
    const std::uint8_t color{toByte(m_eyebrowColor)};
    return {static_cast<std::uint8_t>((eyebrowType << 3) | (m_rotation >> 2)),
            static_cast<std::uint8_t>((m_rotation & 0x03) << 6),
            static_cast<std::uint8_t>((color << 5) | (m_size << 1) | (m_y >> 4)),
            static_cast<std::uint8_t>(((m_y & 0x0F) << 4) | m_x)};
}

constexpr std::variant<std::monostate, Eyebrows::Error> Eyebrows::setRotation(
        const std::uint16_t rotation) {
    if (rotation > kMaxRotation) {
        return Error::RotationInvalid;
    }
    m_rotation = rotation;
    return {};
}

constexpr std::variant<std::monostate, Eyebrows::Error> Eyebrows::setSize(
        const std::uint16_t size) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    m_size = size;
    return {};
}

constexpr std::variant<std::monostate, Eyebrows::Error> Eyebrows::setX(const std::uint16_t x) {
    if (x > kMaxX) {
        return Error::XInvalid;
    }
    m_x = x;
    return {};
}

constexpr std::variant<std::monostate, Eyebrows::Error> Eyebrows::setY(const std::uint16_t y) {
    if (y < kMinY || y > kMaxY) {
        return Error::YInvalid;
    }
    m_y = y;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_EYEBROWS_HPP
