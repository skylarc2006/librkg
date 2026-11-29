#ifndef RKG_GLASSES_HPP
#define RKG_GLASSES_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Mii glasses styles
enum class GlassesType {
    None = 0x00,
    Square = 0x01,
    Rectangle = 0x02,
    Rounded = 0x03,
    Oval = 0x04,
    CatEye = 0x05,
    SemiOpaqueAviator = 0x06,
    SemiOpaqueRectangle = 0x07,
    SemiOpaqueCatEye = 0x08,
};

[[nodiscard]] constexpr std::uint8_t toByte(const GlassesType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<GlassesType> glassesTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x08) {
        return std::nullopt;
    }
    return static_cast<GlassesType>(byte);
}

/// @brief Mii glasses colors
enum class GlassesColor {
    Black = 0x00,
    Brown = 0x01,
    Red = 0x02,
    Blue = 0x03,
    Yellow = 0x04,
    Gray = 0x05,
};

[[nodiscard]] constexpr std::uint8_t toByte(const GlassesColor value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<GlassesColor> glassesColorFromByte(const std::uint8_t byte) {
    if (byte > 0x05) {
        return std::nullopt;
    }
    return static_cast<GlassesColor>(byte);
}

/// @brief A Mii's glasses style, color, size, and vertical position
class Glasses {
public:
    enum class Error {
        TypeInvalid,
        ColorInvalid,
        SizeInvalid,
        YInvalid,
    };

    static constexpr std::uint16_t kMaxSize{7};
    static constexpr std::uint16_t kMaxY{20};

private:
    std::uint16_t m_y{10};
    std::uint16_t m_size{4};
    GlassesType m_glassesType{GlassesType::None};
    GlassesColor m_glassesColor{GlassesColor::Black};

    constexpr Glasses(std::uint16_t y, std::uint16_t size, GlassesType glassesType,
            GlassesColor glassesColor);

public:
    constexpr Glasses() = default;

    [[nodiscard]] static constexpr std::variant<Glasses, Error> create(std::uint16_t y,
            std::uint16_t size, GlassesType glassesType, GlassesColor glassesColor);

    /// @brief Reads glasses from their 2 bytes in Mii data (offset 0x30-0x31)
    [[nodiscard]] static constexpr std::variant<Glasses, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr std::uint16_t y() const {
        return m_y;
    }
    [[nodiscard]] constexpr std::uint16_t size() const {
        return m_size;
    }
    [[nodiscard]] constexpr GlassesType glassesType() const {
        return m_glassesType;
    }
    [[nodiscard]] constexpr GlassesColor glassesColor() const {
        return m_glassesColor;
    }

    constexpr std::variant<std::monostate, Error> setY(std::uint16_t y);
    constexpr std::variant<std::monostate, Error> setSize(std::uint16_t size);
    constexpr void setGlassesType(const GlassesType glassesType) {
        m_glassesType = glassesType;
    }
    constexpr void setGlassesColor(const GlassesColor glassesColor) {
        m_glassesColor = glassesColor;
    }

    constexpr bool operator==(const Glasses &other) const {
        return m_y == other.m_y && m_size == other.m_size && m_glassesType == other.m_glassesType &&
                m_glassesColor == other.m_glassesColor;
    }
    constexpr bool operator!=(const Glasses &other) const {
        return !(*this == other);
    }
};

constexpr Glasses::Glasses(const std::uint16_t y, const std::uint16_t size,
        const GlassesType glassesType, const GlassesColor glassesColor)
    : m_y{y}, m_size{size}, m_glassesType{glassesType}, m_glassesColor{glassesColor} {}

constexpr std::variant<Glasses, Glasses::Error> Glasses::create(const std::uint16_t y,
        const std::uint16_t size, const GlassesType glassesType, const GlassesColor glassesColor) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    return Glasses{y, size, glassesType, glassesColor};
}

constexpr std::variant<Glasses, Glasses::Error> Glasses::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};

    const auto glassesType{
            glassesTypeFromByte(static_cast<std::uint8_t>(handler.copyByte(0) >> 4))};
    if (!glassesType) {
        return Error::TypeInvalid;
    }
    const auto y{static_cast<std::uint16_t>(handler.copyByte(1) & 0x1F)};
    handler.shiftRight(1);
    const auto glassesColor{
            glassesColorFromByte(static_cast<std::uint8_t>(handler.copyByte(0) & 0x07))};
    if (!glassesColor) {
        return Error::ColorInvalid;
    }
    const auto size{static_cast<std::uint16_t>((handler.copyByte(1) >> 4) & 0x07)};

    return create(y, size, *glassesType, *glassesColor);
}

constexpr std::array<std::uint8_t, 2> Glasses::toBytes() const {
    return {static_cast<std::uint8_t>(
                    (toByte(m_glassesType) << 4) | (toByte(m_glassesColor) << 1) | (m_size >> 3)),
            static_cast<std::uint8_t>(((m_size & 0x07) << 5) | m_y)};
}

constexpr std::variant<std::monostate, Glasses::Error> Glasses::setY(const std::uint16_t y) {
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    m_y = y;
    return {};
}

constexpr std::variant<std::monostate, Glasses::Error> Glasses::setSize(const std::uint16_t size) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    m_size = size;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_GLASSES_HPP
