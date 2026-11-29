#ifndef RKG_HEAD_HPP
#define RKG_HEAD_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief Mii head shapes
enum class HeadShape {
    Sharp = 0x00,
    Rounded = 0x01,
    SharpRoundedSmall = 0x02,
    Large = 0x03,
    SharpSmall = 0x04,
    Flat = 0x05,
    Angular = 0x06,
    FlatRounded = 0x07,
};

[[nodiscard]] constexpr std::uint8_t toByte(const HeadShape value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<HeadShape> headShapeFromByte(const std::uint8_t byte) {
    if (byte > 0x07) {
        return std::nullopt;
    }
    return static_cast<HeadShape>(byte);
}

/// @brief Mii skin tones
enum class SkinTone {
    Beige = 0x00,
    Natural = 0x01,
    WarmIvory = 0x02,
    Ivory = 0x03,
    Honey = 0x04,
    Chestnut = 0x05,
};

[[nodiscard]] constexpr std::uint8_t toByte(const SkinTone value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<SkinTone> skinToneFromByte(const std::uint8_t byte) {
    if (byte > 0x05) {
        return std::nullopt;
    }
    return static_cast<SkinTone>(byte);
}

/// @brief Mii facial features
enum class FaceFeatures {
    None = 0x00,
    CheekPorcelain = 0x01,
    CheekPorcelainEyeShadowBlue = 0x02,
    Freckles = 0x03,
    UnderTheEyes = 0x04,
    FacialPain = 0x05,
    Cheeks = 0x06,
    Chin = 0x07,
    BrowDroop = 0x08,
    LionsManeBeard = 0x09,
    MouthFrown = 0x0A,
    FoldsCrowsFrown = 0x0B,
};

[[nodiscard]] constexpr std::uint8_t toByte(const FaceFeatures value) {
    return static_cast<std::uint8_t>(value);
}

[[nodiscard]] constexpr std::optional<FaceFeatures> faceFeaturesFromByte(const std::uint8_t byte) {
    if (byte > 0x0B) {
        return std::nullopt;
    }
    return static_cast<FaceFeatures>(byte);
}

/// @brief A Mii's head shape, skin tone, and facial feature
class Head {
public:
    enum class Error {
        ShapeInvalid,
        SkinToneInvalid,
        FaceFeaturesInvalid,
    };

private:
    HeadShape m_shape{HeadShape::Sharp};
    SkinTone m_skinTone{SkinTone::Beige};
    FaceFeatures m_faceFeatures{FaceFeatures::None};

public:
    constexpr Head() = default;
    constexpr Head(HeadShape shape, SkinTone skinTone, FaceFeatures faceFeatures);

    /// @brief Reads a head from its 2 bytes in Mii data (offset 0x20-0x21).
    [[nodiscard]] static constexpr std::variant<Head, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr HeadShape shape() const {
        return m_shape;
    }
    [[nodiscard]] constexpr SkinTone skinTone() const {
        return m_skinTone;
    }
    [[nodiscard]] constexpr FaceFeatures faceFeatures() const {
        return m_faceFeatures;
    }

    constexpr void setShape(const HeadShape shape) {
        m_shape = shape;
    }
    constexpr void setSkinTone(const SkinTone skinTone) {
        m_skinTone = skinTone;
    }
    constexpr void setFaceFeatures(const FaceFeatures faceFeatures) {
        m_faceFeatures = faceFeatures;
    }

    constexpr bool operator==(const Head &other) const {
        return m_shape == other.m_shape && m_skinTone == other.m_skinTone &&
                m_faceFeatures == other.m_faceFeatures;
    }
    constexpr bool operator!=(const Head &other) const {
        return !(*this == other);
    }
};

constexpr Head::Head(const HeadShape shape, const SkinTone skinTone,
        const FaceFeatures faceFeatures)
    : m_shape{shape}, m_skinTone{skinTone}, m_faceFeatures{faceFeatures} {}

constexpr std::variant<Head, Head::Error> Head::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};

    handler.shiftRight(5);
    const auto shape{headShapeFromByte(handler.copyByte(0))};
    handler.shiftRight(1);
    const std::uint8_t byte{handler.copyByte(1)};

    if (!shape) {
        return Error::ShapeInvalid;
    }
    const auto skinTone{skinToneFromByte(static_cast<std::uint8_t>((byte >> 4) & 0x07))};
    if (!skinTone) {
        return Error::SkinToneInvalid;
    }
    const auto faceFeatures{faceFeaturesFromByte(static_cast<std::uint8_t>(byte & 0x0F))};
    if (!faceFeatures) {
        return Error::FaceFeaturesInvalid;
    }
    return Head{*shape, *skinTone, *faceFeatures};
}

constexpr std::array<std::uint8_t, 2> Head::toBytes() const {
    const std::uint8_t shape{toByte(m_shape)};
    const std::uint8_t skinTone{toByte(m_skinTone)};
    const std::uint8_t faceFeatures{toByte(m_faceFeatures)};
    return {static_cast<std::uint8_t>((shape << 5) | (skinTone << 2) | (faceFeatures >> 2)),
            static_cast<std::uint8_t>((faceFeatures & 0x03) << 6)};
}

} // namespace rkg::header::mii

#endif // RKG_HEAD_HPP
