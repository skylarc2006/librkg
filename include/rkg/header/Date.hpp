#ifndef RKG_DATE_HPP
#define RKG_DATE_HPP

#include <array>
#include <cstdint>
#include <iomanip>
#include <ostream>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <tuple>
#include <variant>

namespace rkg::header {

/// @brief A date a ghost was set on. Every valid date between 2000-01-01 and 2099-12-31 can be
/// represented.
class Date {
public:
    enum class Error {
        YearInvalid,
        MonthInvalid,
        DayInvalid,
    };

    static constexpr std::uint16_t kMaxYear{2099};
    static constexpr std::uint16_t kMinYear{2000};
    static constexpr std::uint16_t kMaxMonth{12};
    static constexpr std::uint16_t kMaxDay{31};

private:
    std::uint16_t m_year{kMinYear};
    std::uint16_t m_month{1};
    std::uint16_t m_day{1};

    constexpr Date(std::uint16_t year, std::uint16_t month, std::uint16_t day);

public:
    [[nodiscard]] static constexpr std::variant<Date, Error> create(std::uint16_t year,
            std::uint16_t month, std::uint16_t day);

    /// @brief Returns the number of days in the given month of the given year (0 if the month is
    /// invalid).
    [[nodiscard]] static constexpr std::uint16_t daysInMonth(std::uint16_t year,
            std::uint16_t month);

    /// @brief Reads a date from 3 packed bytes (header offset 0x09-0x0B):
    /// ```text
    /// Byte 1: XXXXYYYY
    /// Byte 2: YYYMMMMD
    /// Byte 3: DDDDXXXX
    /// ```
    /// where `Y` = year (offset from 2000), `M` = month, and `D` = day bits.
    [[nodiscard]] static constexpr std::variant<Date, Error> fromBytes(ByteSpan bytes);

    /// @brief Returns the date packed into 3 bytes; see fromBytes(). The `X` bits are left as 0.
    [[nodiscard]] constexpr std::array<std::uint8_t, 3> toBytes() const;

    [[nodiscard]] constexpr std::uint16_t year() const {
        return m_year;
    }

    [[nodiscard]] constexpr std::uint16_t month() const {
        return m_month;
    }

    [[nodiscard]] constexpr std::uint16_t day() const {
        return m_day;
    }

    constexpr auto operator<(const Date &other) const;
    constexpr auto operator<=(const Date &other) const;
    constexpr auto operator==(const Date &other) const;
    constexpr auto operator>=(const Date &other) const;
    constexpr auto operator>(const Date &other) const;
    constexpr auto operator!=(const Date &other) const;
};

constexpr Date::Date(const std::uint16_t year, const std::uint16_t month, const std::uint16_t day)
    : m_year{year}, m_month{month}, m_day{day} {}

constexpr std::uint16_t Date::daysInMonth(const std::uint16_t year, const std::uint16_t month) {
    switch (month) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 2:
        // Every year divisible by 4 between 2000 and 2099 is a leap year
        return year % 4 == 0 ? 29 : 28;
    default:
        return 0;
    }
}

constexpr std::variant<Date, Date::Error> Date::create(const std::uint16_t year,
        const std::uint16_t month, const std::uint16_t day) {
    if (year < kMinYear || year > kMaxYear) {
        return Error::YearInvalid;
    }

    if (month < 1 || month > kMaxMonth) {
        return Error::MonthInvalid;
    }

    if (day < 1 || day > daysInMonth(year, month)) {
        return Error::DayInvalid;
    }

    return Date{year, month, day};
}

constexpr std::variant<Date, Date::Error> Date::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(3))};

    handler.shiftRight(4);
    const auto year{static_cast<std::uint16_t>((handler.copyByte(1) >> 1) + kMinYear)};
    const auto day{static_cast<std::uint16_t>(handler.copyByte(2) & 0x1F)};
    handler.shiftRight(5);
    const auto month{static_cast<std::uint16_t>(handler.copyByte(2) & 0x0F)};

    return create(year, month, day);
}

constexpr std::array<std::uint8_t, 3> Date::toBytes() const {
    const auto year{static_cast<std::uint8_t>(m_year - kMinYear)};
    return {static_cast<std::uint8_t>(year >> 3),
            static_cast<std::uint8_t>(((year & 0x07) << 5) | (m_month << 1) | (m_day >> 4)),
            static_cast<std::uint8_t>((m_day & 0x0F) << 4)};
}

constexpr auto Date::operator<(const Date &other) const {
    return std::tie(m_year, m_month, m_day) < std::tie(other.m_year, other.m_month, other.m_day);
}

constexpr auto Date::operator<=(const Date &other) const {
    return std::tie(m_year, m_month, m_day) <= std::tie(other.m_year, other.m_month, other.m_day);
}

constexpr auto Date::operator==(const Date &other) const {
    return std::tie(m_year, m_month, m_day) == std::tie(other.m_year, other.m_month, other.m_day);
}

constexpr auto Date::operator>=(const Date &other) const {
    return std::tie(m_year, m_month, m_day) >= std::tie(other.m_year, other.m_month, other.m_day);
}

constexpr auto Date::operator>(const Date &other) const {
    return std::tie(m_year, m_month, m_day) > std::tie(other.m_year, other.m_month, other.m_day);
}

constexpr auto Date::operator!=(const Date &other) const {
    return std::tie(m_year, m_month, m_day) != std::tie(other.m_year, other.m_month, other.m_day);
}

/// @brief Formats Date object as 'YYYY-MM-DD'.
inline std::ostream &operator<<(std::ostream &out, const Date &date) {
    // grab current ostream fill to restore after sending the date
    const char previousFill = out.fill();

    out << std::setfill('0') << std::setw(4) << date.year() << '-' << std::setw(2) << date.month()
        << '-' << std::setw(2) << date.day();

    out << std::setfill(previousFill);
    return out;
}

} // namespace rkg::header

#endif // RKG_DATE_HPP
