#ifndef RKG_BUILD_HPP
#define RKG_BUILD_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief A Mii's body proportions.
class Build {
public:
    enum class Error {
        HeightInvalid,
        WeightInvalid,
    };

    static constexpr std::uint16_t kMaxHeight{127};
    static constexpr std::uint16_t kMaxWeight{127};

private:
    std::uint16_t m_height{64};
    std::uint16_t m_weight{64};

    constexpr Build(std::uint16_t height, std::uint16_t weight);

public:
    constexpr Build() = default;

    [[nodiscard]] static constexpr std::variant<Build, Error> create(std::uint16_t height,
            std::uint16_t weight);

    /// @brief Reads a build from its 2 bytes in Mii data (offset 0x16-0x17)
    [[nodiscard]] static constexpr std::variant<Build, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr std::uint16_t height() const {
        return m_height;
    }
    [[nodiscard]] constexpr std::uint16_t weight() const {
        return m_weight;
    }

    constexpr std::variant<std::monostate, Error> setHeight(std::uint16_t height);
    constexpr std::variant<std::monostate, Error> setWeight(std::uint16_t weight);

    constexpr bool operator==(const Build &other) const {
        return m_height == other.m_height && m_weight == other.m_weight;
    }
    constexpr bool operator!=(const Build &other) const {
        return !(*this == other);
    }
};

constexpr Build::Build(const std::uint16_t height, const std::uint16_t weight)
    : m_height{height}, m_weight{weight} {}

constexpr std::variant<Build, Build::Error> Build::create(const std::uint16_t height,
        const std::uint16_t weight) {
    if (height > kMaxHeight) {
        return Error::HeightInvalid;
    }
    if (weight > kMaxWeight) {
        return Error::WeightInvalid;
    }
    return Build{height, weight};
}

constexpr std::variant<Build, Build::Error> Build::fromBytes(const ByteSpan bytes) {
    const auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};
    return create(handler.copyByte(0), handler.copyByte(1));
}

constexpr std::array<std::uint8_t, 2> Build::toBytes() const {
    return {static_cast<std::uint8_t>(m_height), static_cast<std::uint8_t>(m_weight)};
}

constexpr std::variant<std::monostate, Build::Error> Build::setHeight(const std::uint16_t height) {
    if (height > kMaxHeight) {
        return Error::HeightInvalid;
    }
    m_height = height;
    return {};
}

constexpr std::variant<std::monostate, Build::Error> Build::setWeight(const std::uint16_t weight) {
    if (weight > kMaxWeight) {
        return Error::WeightInvalid;
    }
    m_weight = weight;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_BUILD_HPP
