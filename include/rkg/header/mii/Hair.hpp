#ifndef RKG_HAIR_HPP
#define RKG_HAIR_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/header/mii/HairColor.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Hair styles
enum class HairType {
    NormalLong = 0x21,
    NormalMedium = 0x28,
    FrontLock = 0x33,
    PartingExtraLong = 0x2C,
    MilitaryParting = 0x27,
    PartingExtraLongCurved = 0x46,
    ShortUnknown3 = 0x2D,
    PeaksSquared = 0x31,
    ShortUnknown5 = 0x3B,
    Peaks = 0x38,
    PeaksRounded = 0x44,
    PeaksLongBottom = 0x1F,
    NormalLongBottom = 0x20,
    NormalShort = 0x2F,
    NormalExtraLong = 0x25,
    PartingLong = 0x30,
    PartingMiddleLong = 0x42,
    PartingSquared = 0x34,
    LongRounded = 0x3A,
    PartingLongBottom = 0x32,
    PartingShort = 0x37,
    PartingFrontPeaks = 0x40,
    NormalUnknown1 = 0x3C,
    PeaksSide = 0x3E,
    PartingPeaks = 0x2B,
    PeaksTop = 0x26,
    DreadLocks = 0x2A,
    Short = 0x17,
    ShortUnknown4 = 0x43,
    Afro = 0x36,
    Military = 0x24,
    NoneTop = 0x29,
    ShortUnknown6 = 0x41,
    None = 0x1E,
    Caps = 0x39,
    Beanie = 0x22,
    LongUnknown1 = 0x0C,
    LongUnknown40 = 0x0D,
    LongUnknown38 = 0x45,
    LongUnknown60 = 0x1A,
    LongUnknown16 = 0x04,
    LongUnknown36 = 0x19,
    LongUnknown56 = 0x01,
    PartingFrontTwoLongBackPonyTails = 0x13,
    LongUnknown31 = 0x05,
    LongUnknown20 = 0x08,
    LongUnknown15 = 0x1B,
    LongUnknown52 = 0x07,
    LongUnknown7 = 0x0E,
    LongUnknown23 = 0x03,
    PartingExtraLongRounded = 0x16,
    LongUnknown3 = 0x0A,
    LongUnknown11 = 0x06,
    LongUnknown12 = 0x14,
    LongUnknown29 = 0x0B,
    LongUnknown27 = 0x3F,
    LongUnknown17 = 0x11,
    LongUnknown39 = 0x23,
    LongUnknown24 = 0x15,
    LongUnknown25 = 0x00,
    LongUnknown61 = 0x3D,
    LongUnknown2 = 0x10,
    StrandsTwoShortSidedPonyTails = 0x2E,
    TwoFrontStrandsLongBackPonyTail = 0x09,
    LongUnknown65 = 0x12,
    LongUnknown63 = 0x02,
    ShortFrontTwoBackPonyTails = 0x1C,
    LongUnknown43 = 0x35,
    LongUnknown47 = 0x47,
    LongUnknown44 = 0x18,
    LongUnknown53 = 0x0F,
    LongUnknown51 = 0x1D,
};

[[nodiscard]] constexpr std::uint8_t toByte(const HairType value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<HairType> hairTypeFromByte(const std::uint8_t byte) {
    if (byte > 0x47) {
        return std::nullopt;
    }
    return static_cast<HairType>(byte);
}

/// @brief A Mii's hair style, color, and flip setting
class Hair {
public:
    enum class Error {
        TypeInvalid,
        ColorInvalid,
    };

private:
    HairType m_hairType{HairType::NormalLong};
    HairColor m_hairColor{HairColor::Black};
    bool m_flipped{};

public:
    constexpr Hair() = default;
    constexpr Hair(HairType hairType, HairColor hairColor, bool flipped);

    /// @brief Reads hair from its 2 bytes in Mii data (offset 0x22-0x23).
    [[nodiscard]] static constexpr std::variant<Hair, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr HairType hairType() const {
        return m_hairType;
    }
    [[nodiscard]] constexpr HairColor hairColor() const {
        return m_hairColor;
    }
    [[nodiscard]] constexpr bool isFlipped() const {
        return m_flipped;
    }

    constexpr void setHairType(const HairType hairType) {
        m_hairType = hairType;
    }
    constexpr void setHairColor(const HairColor hairColor) {
        m_hairColor = hairColor;
    }
    constexpr void setFlipped(const bool flipped) {
        m_flipped = flipped;
    }

    constexpr bool operator==(const Hair &other) const {
        return m_hairType == other.m_hairType && m_hairColor == other.m_hairColor &&
                m_flipped == other.m_flipped;
    }
    constexpr bool operator!=(const Hair &other) const {
        return !(*this == other);
    }
};

constexpr Hair::Hair(const HairType hairType, const HairColor hairColor, const bool flipped)
    : m_hairType{hairType}, m_hairColor{hairColor}, m_flipped{flipped} {}

constexpr std::variant<Hair, Hair::Error> Hair::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};
    handler.shiftRight(1);

    const bool flipped{handler.readBool(12)};
    const auto hairType{hairTypeFromByte(handler.copyByte(0))};
    if (!hairType) {
        return Error::TypeInvalid;
    }
    const auto hairColor{hairColorFromByte(static_cast<std::uint8_t>(handler.copyByte(1) >> 5))};
    if (!hairColor) {
        return Error::ColorInvalid;
    }
    return Hair{*hairType, *hairColor, flipped};
}

constexpr std::array<std::uint8_t, 2> Hair::toBytes() const {
    const std::uint8_t hairType{toByte(m_hairType)};
    const std::uint8_t hairColor{toByte(m_hairColor)};
    return {static_cast<std::uint8_t>((hairType << 1) | (hairColor >> 2)),
            static_cast<std::uint8_t>(((hairColor & 0x03) << 6) | (m_flipped ? 0x20 : 0x00))};
}

} // namespace rkg::header::mii

#endif // RKG_HAIR_HPP
