#ifndef RKG_BIRTHDAY_HPP
#define RKG_BIRTHDAY_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <variant>

namespace rkg::header::mii {

/// @brief A Mii's birthday.
class Birthday {
public:
    enum class Error {
        MonthInvalid,
        DayInvalid,
    };

private:
    std::optional<std::uint16_t> m_month{};
    std::optional<std::uint16_t> m_day{};

    constexpr Birthday(std::optional<std::uint16_t> month, std::optional<std::uint16_t> day);

public:
    /// @brief Constructs an unset birthday.
    constexpr Birthday() = default;

    /// @brief Creates a birthday. A month of 0 creates an unset birthday (regardless of the day)
    [[nodiscard]] static constexpr std::variant<Birthday, Error> create(std::uint16_t month,
            std::uint16_t day);

    /// @brief Reads a birthday from the first 2 bytes of Mii data
    [[nodiscard]] static constexpr std::variant<Birthday, Error> fromBytes(ByteSpan bytes);

    /// @brief Returns the birthday packed into 2 bytes. An unset birthday is all zeroes
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    /// @brief Returns the month, or std::nullopt if the birthday is unset
    [[nodiscard]] constexpr std::optional<std::uint16_t> month() const {
        return m_month;
    }
    /// @brief Returns the day, or std::nullopt if the birthday is unset
    [[nodiscard]] constexpr std::optional<std::uint16_t> day() const {
        return m_day;
    }

    constexpr bool operator==(const Birthday &other) const {
        return m_month == other.m_month && m_day == other.m_day;
    }
    constexpr bool operator!=(const Birthday &other) const {
        return !(*this == other);
    }
};

constexpr Birthday::Birthday(const std::optional<std::uint16_t> month,
        const std::optional<std::uint16_t> day)
    : m_month{month}, m_day{day} {}

constexpr std::variant<Birthday, Birthday::Error> Birthday::create(const std::uint16_t month,
        const std::uint16_t day) {
    if (month == 0) {
        return Birthday{};
    }

    // A birthday with only a month is not possible
    if (day == 0) {
        return Error::DayInvalid;
    }

    switch (month) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        if (day > 31) {
            return Error::DayInvalid;
        }
        break;
    case 4:
    case 6:
    case 9:
    case 11:
        if (day > 30) {
            return Error::DayInvalid;
        }
        break;
    case 2:
        if (day > 29) {
            return Error::DayInvalid;
        }
        break;
    default:
        return Error::MonthInvalid;
    }

    return Birthday{month, day};
}

constexpr std::variant<Birthday, Birthday::Error> Birthday::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};
    handler.shiftRight(2);
    return create(static_cast<std::uint16_t>(handler.copyByte(0) & 0x0F),
            static_cast<std::uint16_t>(handler.copyByte(1) >> 3));
}

constexpr std::array<std::uint8_t, 2> Birthday::toBytes() const {
    if (!m_month || !m_day) {
        return {0, 0};
    }
    return {static_cast<std::uint8_t>((*m_month << 2) | (*m_day >> 3)),
            static_cast<std::uint8_t>((*m_day & 0x07) << 5)};
}

} // namespace rkg::header::mii

#endif // RKG_BIRTHDAY_HPP
