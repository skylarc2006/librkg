#ifndef RKG_LIPS_HPP
#define RKG_LIPS_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Mii lip styles
enum class LipsType {
    Neutral = 0x17,
    NeutralLips = 0x01,
    Smile = 0x13,
    SmileStroke = 0x15,
    SmileTeeth = 0x16,
    LipsSmall = 0x05,
    LipsLarge = 0x00,
    Wave = 0x08,
    WaveAngrySmall = 0x0A,
    NeutralStrokeLarge = 0x10,
    TeethSurprised = 0x06,
    LipsExtraLarge = 0x0D,
    LipsUp = 0x07,
    NeutralDown = 0x09,
    Surprised = 0x02,
    TeethMiddle = 0x11,
    NeutralStroke = 0x03,
    LipsExtraSmall = 0x04,
    Malicious = 0x0F,
    LipsDual = 0x0B,
    NeutralComma = 0x14,
    NeutralUp = 0x12,
    TeethLarge = 0x0E,
    WaveAngry = 0x0C,
};

[[nodiscard]] constexpr std::uint8_t toByte(const LipsType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<LipsType> lipsTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x17) {
        return std::nullopt;
    }
    return static_cast<LipsType>(byte);
}

/// @brief Mii lip colors
enum class LipsColor {
    Orange = 0x00,
    Red = 0x01,
    Pink = 0x02,
};

[[nodiscard]] constexpr std::uint8_t toByte(const LipsColor value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<LipsColor> lipsColorFromByte(const std::uint8_t byte) {
    if (byte > 0x02) {
        return std::nullopt;
    }
    return static_cast<LipsColor>(byte);
}

/// @brief A Mii's lip style, color, size, and vertical position
class Lips {
public:
    enum class Error {
        TypeInvalid,
        ColorInvalid,
        SizeInvalid,
        YInvalid,
    };

    static constexpr std::uint16_t kMaxSize{8};
    static constexpr std::uint16_t kMaxY{18};

private:
    std::uint16_t m_y{13};
    std::uint16_t m_size{4};
    LipsType m_lipsType{LipsType::Neutral};
    LipsColor m_lipsColor{LipsColor::Orange};

    constexpr Lips(std::uint16_t y, std::uint16_t size, LipsType lipsType, LipsColor lipsColor);

public:
    constexpr Lips() = default;

    [[nodiscard]] static constexpr std::variant<Lips, Error> create(std::uint16_t y,
            std::uint16_t size, LipsType lipsType, LipsColor lipsColor);

    /// @brief Reads lips from their 2 bytes in Mii data (offset 0x2E-0x2F).
    [[nodiscard]] static constexpr std::variant<Lips, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr std::uint16_t y() const {
        return m_y;
    }
    [[nodiscard]] constexpr std::uint16_t size() const {
        return m_size;
    }
    [[nodiscard]] constexpr LipsType lipsType() const {
        return m_lipsType;
    }
    [[nodiscard]] constexpr LipsColor lipsColor() const {
        return m_lipsColor;
    }

    constexpr std::variant<std::monostate, Error> setY(std::uint16_t y);
    constexpr std::variant<std::monostate, Error> setSize(std::uint16_t size);
    constexpr void setLipsType(const LipsType lipsType) {
        m_lipsType = lipsType;
    }
    constexpr void setLipsColor(const LipsColor lipsColor) {
        m_lipsColor = lipsColor;
    }

    constexpr bool operator==(const Lips &other) const {
        return m_y == other.m_y && m_size == other.m_size && m_lipsType == other.m_lipsType &&
                m_lipsColor == other.m_lipsColor;
    }
    constexpr bool operator!=(const Lips &other) const {
        return !(*this == other);
    }
};

constexpr Lips::Lips(const std::uint16_t y, const std::uint16_t size, const LipsType lipsType,
        const LipsColor lipsColor)
    : m_y{y}, m_size{size}, m_lipsType{lipsType}, m_lipsColor{lipsColor} {}

constexpr std::variant<Lips, Lips::Error> Lips::create(const std::uint16_t y,
        const std::uint16_t size, const LipsType lipsType, const LipsColor lipsColor) {
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    return Lips{y, size, lipsType, lipsColor};
}

constexpr std::variant<Lips, Lips::Error> Lips::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};

    const auto lipsType{lipsTypeFromByte(static_cast<std::uint8_t>(handler.copyByte(0) >> 3))};
    if (!lipsType) {
        return Error::TypeInvalid;
    }
    const auto y{static_cast<std::uint16_t>(handler.copyByte(1) & 0x1F)};
    handler.shiftRight(1);
    const auto lipsColor{lipsColorFromByte(static_cast<std::uint8_t>(handler.copyByte(0) & 0x03))};
    if (!lipsColor) {
        return Error::ColorInvalid;
    }
    const auto size{static_cast<std::uint16_t>(handler.copyByte(1) >> 4)};

    return create(y, size, *lipsType, *lipsColor);
}

constexpr std::array<std::uint8_t, 2> Lips::toBytes() const {
    return {static_cast<std::uint8_t>(
                    (toByte(m_lipsType) << 3) | (toByte(m_lipsColor) << 1) | (m_size >> 3)),
            static_cast<std::uint8_t>(((m_size & 0x07) << 5) | m_y)};
}

constexpr std::variant<std::monostate, Lips::Error> Lips::setY(const std::uint16_t y) {
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    m_y = y;
    return {};
}

constexpr std::variant<std::monostate, Lips::Error> Lips::setSize(const std::uint16_t size) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    m_size = size;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_LIPS_HPP
