#ifndef RKG_MOLE_HPP
#define RKG_MOLE_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief A Mii's mole visibility, position, and size
class Mole {
public:
    enum class Error {
        SizeInvalid,
        YInvalid,
        XInvalid,
    };

    static constexpr std::uint16_t kMaxX{16};
    static constexpr std::uint16_t kMaxY{30};
    static constexpr std::uint16_t kMaxSize{8};

private:
    bool m_hasMole{};
    std::uint16_t m_x{2};
    std::uint16_t m_y{20};
    std::uint16_t m_size{4};

    constexpr Mole(bool hasMole, std::uint16_t x, std::uint16_t y, std::uint16_t size);

public:
    constexpr Mole() = default;

    [[nodiscard]] static constexpr std::variant<Mole, Error> create(bool hasMole, std::uint16_t x,
            std::uint16_t y, std::uint16_t size);

    /// @brief Reads a mole from its 2 bytes in Mii data (offset 0x34-0x35)
    [[nodiscard]] static constexpr std::variant<Mole, Error> fromBytes(ByteSpan bytes);
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] constexpr bool hasMole() const {
        return m_hasMole;
    }
    [[nodiscard]] constexpr std::uint16_t x() const {
        return m_x;
    }
    [[nodiscard]] constexpr std::uint16_t y() const {
        return m_y;
    }
    [[nodiscard]] constexpr std::uint16_t size() const {
        return m_size;
    }

    constexpr void setHasMole(const bool hasMole) {
        m_hasMole = hasMole;
    }
    constexpr std::variant<std::monostate, Error> setX(std::uint16_t x);
    constexpr std::variant<std::monostate, Error> setY(std::uint16_t y);
    constexpr std::variant<std::monostate, Error> setSize(std::uint16_t size);

    constexpr bool operator==(const Mole &other) const {
        return m_hasMole == other.m_hasMole && m_x == other.m_x && m_y == other.m_y &&
                m_size == other.m_size;
    }
    constexpr bool operator!=(const Mole &other) const {
        return !(*this == other);
    }
};

constexpr Mole::Mole(const bool hasMole, const std::uint16_t x, const std::uint16_t y,
        const std::uint16_t size)
    : m_hasMole{hasMole}, m_x{x}, m_y{y}, m_size{size} {}

constexpr std::variant<Mole, Mole::Error> Mole::create(const bool hasMole, const std::uint16_t x,
        const std::uint16_t y, const std::uint16_t size) {
    if (x > kMaxX) {
        return Error::XInvalid;
    }
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    return Mole{hasMole, x, y, size};
}

constexpr std::variant<Mole, Mole::Error> Mole::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};

    const bool hasMole{handler.readBool(7)};
    handler.shiftRight(1);
    const auto x{static_cast<std::uint16_t>(handler.copyByte(1) & 0x1F)};
    handler.shiftRight(2);
    const auto y{static_cast<std::uint16_t>(handler.copyByte(1) >> 3)};
    const auto size{static_cast<std::uint16_t>(handler.copyByte(0) & 0x0F)};

    return create(hasMole, x, y, size);
}

constexpr std::array<std::uint8_t, 2> Mole::toBytes() const {
    return {static_cast<std::uint8_t>(((m_hasMole ? 1 : 0) << 7) | (m_size << 3) | (m_y >> 2)),
            static_cast<std::uint8_t>(((m_y & 0x03) << 6) | (m_x << 1))};
}

constexpr std::variant<std::monostate, Mole::Error> Mole::setX(const std::uint16_t x) {
    if (x > kMaxX) {
        return Error::XInvalid;
    }
    m_x = x;
    return {};
}

constexpr std::variant<std::monostate, Mole::Error> Mole::setY(const std::uint16_t y) {
    if (y > kMaxY) {
        return Error::YInvalid;
    }
    m_y = y;
    return {};
}

constexpr std::variant<std::monostate, Mole::Error> Mole::setSize(const std::uint16_t size) {
    if (size > kMaxSize) {
        return Error::SizeInvalid;
    }
    m_size = size;
    return {};
}

} // namespace rkg::header::mii

#endif // RKG_MOLE_HPP
