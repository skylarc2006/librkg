#ifndef RKG_FACIAL_HAIR_HPP
#define RKG_FACIAL_HAIR_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/header/mii/HairColor.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Mii beard styles
enum class BeardType {
    None = 0x00,
    Goatee = 0x01,
    GoateeLong = 0x02,
    LionsManeLong = 0x03,
};

[[nodiscard]] constexpr std::uint8_t toByte(const BeardType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<BeardType> beardTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x03) {
        return std::nullopt;
    }
    return static_cast<BeardType>(byte);
}

/// @brief Mii mustache styles
enum class MustacheType {
    None = 0x00,
    Walrus = 0x01,
    Pencil = 0x02,
    Horseshoe = 0x03,
};

[[nodiscard]] constexpr std::uint8_t toByte(const MustacheType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<MustacheType> mustacheTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x03) {
        return std::nullopt;
    }
    return static_cast<MustacheType>(byte);
}

/// @brief A Mii's beard and mustache style, color, mustache size, and mustache position
class FacialHair {
public:
    enum class Error {
        BeardTypeInvalid,
        MustacheTypeInvalid,
        ColorInvalid,
        SizeInvalid,
        YInvalid,
    };

    static constexpr std::uint16_t kMaxMustacheSize{8};
    static constexpr std::uint16_t kMaxMustacheY{16};

private:
    BeardType m_beardType{BeardType::None};
    MustacheType m_mustacheType{MustacheType::None};
    HairColor m_color{HairColor::Black};
    std::uint16_t m_mustacheSize{4};
    std::uint16_t m_mustacheY{10};

    constexpr FacialHair(BeardType beardType, MustacheType mustacheType, HairColor color,
            std::uint16_t mustacheSize, std::uint16_t mustacheY);

public:
    constexpr FacialHair() = default;

    [[nodiscard]] static constexpr std::variant<FacialHair, Error> create(BeardType beardType,
            MustacheType mustacheType, HairColor color, std::uint16_t mustacheSize,
            std::uint16_t mustacheY);

    /// @brief Reads facial hair from its 2 bytes in Mii data (offset 0x32-0x33)
    [[nodiscard]] static constexpr std::variant<FacialHair, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr BeardType beardType() const {
        return m_beardType;
    }
    [[nodiscard]] constexpr MustacheType mustacheType() const {
        return m_mustacheType;
    }
    [[nodiscard]] constexpr HairColor color() const {
        return m_color;
    }
    [[nodiscard]] constexpr std::uint16_t mustacheSize() const {
        return m_mustacheSize;
    }
    [[nodiscard]] constexpr std::uint16_t mustacheY() const {
        return m_mustacheY;
    }

    constexpr void setBeardType(const BeardType beardType) {
        m_beardType = beardType;
    }
    constexpr void setMustacheType(const MustacheType mustacheType) {
        m_mustacheType = mustacheType;
    }
    constexpr void setColor(const HairColor color) {
        m_color = color;
    }
    constexpr std::variant<std::monostate, Error> setMustacheSize(std::uint16_t mustacheSize);
    constexpr std::variant<std::monostate, Error> setMustacheY(std::uint16_t mustacheY);

    constexpr bool operator==(const FacialHair &other) const {
        return m_beardType == other.m_beardType && m_mustacheType == other.m_mustacheType &&
                m_color == other.m_color && m_mustacheSize == other.m_mustacheSize &&
                m_mustacheY == other.m_mustacheY;
    }
    constexpr bool operator!=(const FacialHair &other) const {
        return !(*this == other);
    }
};

constexpr FacialHair::FacialHair(const BeardType beardType, const MustacheType mustacheType,
        const HairColor color, const std::uint16_t mustacheSize, const std::uint16_t mustacheY)
    : m_beardType{beardType}, m_mustacheType{mustacheType}, m_color{color},
      m_mustacheSize{mustacheSize}, m_mustacheY{mustacheY} {}

constexpr std::variant<FacialHair, FacialHair::Error> FacialHair::create(const BeardType beardType,
        const MustacheType mustacheType, const HairColor color, const std::uint16_t mustacheSize,
        const std::uint16_t mustacheY) {
    if (mustacheSize > kMaxMustacheSize) {
        return Error::SizeInvalid;
    }
    if (mustacheY > kMaxMustacheY) {
        return Error::YInvalid;
    }
    return FacialHair{beardType, mustacheType, color, mustacheSize, mustacheY};
}

constexpr std::variant<FacialHair, FacialHair::Error> FacialHair::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};

    const auto mustacheY{static_cast<std::uint16_t>(handler.copyByte(1) & 0x1F)};
    handler.shiftRight(1);
    const auto mustacheSize{static_cast<std::uint16_t>(handler.copyByte(1) >> 4)};
    const auto color{hairColorFromByte(static_cast<std::uint8_t>(handler.copyByte(0) & 0x07))};
    if (!color) {
        return Error::ColorInvalid;
    }
    const auto mustacheType{
            mustacheTypeFromByte(static_cast<std::uint8_t>(handler.copyByte(0) >> 5))};
    if (!mustacheType) {
        return Error::MustacheTypeInvalid;
    }
    const auto beardType{
            beardTypeFromByte(static_cast<std::uint8_t>((handler.copyByte(0) >> 3) & 0x03))};
    if (!beardType) {
        return Error::BeardTypeInvalid;
    }

    return create(*beardType, *mustacheType, *color, mustacheSize, mustacheY);
}

constexpr std::array<std::uint8_t, 2> FacialHair::toBytes() const {
    return {static_cast<std::uint8_t>((toByte(m_mustacheType) << 6) | (toByte(m_beardType) << 4) |
                    (toByte(m_color) << 1) | (m_mustacheSize >> 3)),
            static_cast<std::uint8_t>(((m_mustacheSize & 0x07) << 5) | m_mustacheY)};
}

constexpr std::variant<std::monostate, FacialHair::Error> FacialHair::setMustacheSize(
        const std::uint16_t mustacheSize) {
    if (mustacheSize > kMaxMustacheSize) {
        return Error::SizeInvalid;
    }
    m_mustacheSize = mustacheSize;
    return {};
}

constexpr std::variant<std::monostate, FacialHair::Error> FacialHair::setMustacheY(
        const std::uint16_t mustacheY) {
    if (mustacheY > kMaxMustacheY) {
        return Error::YInvalid;
    }
    m_mustacheY = mustacheY;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_FACIAL_HAIR_HPP
