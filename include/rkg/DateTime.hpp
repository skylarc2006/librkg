#ifndef RKG_DATE_TIME_HPP
#define RKG_DATE_TIME_HPP

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <ostream>
#include <tuple>
#include <variant>

namespace rkg {

/// @brief A calendar date and time without a time zone, with nanosecond precision
class DateTime {
public:
    enum class Error {
        MonthInvalid,
        DayInvalid,
        HourInvalid,
        MinuteInvalid,
        SecondInvalid,
        NanosecondInvalid,
    };

private:
    /// @brief Seconds since 1970-01-01 00:00:00
    std::int64_t m_seconds{};
    /// @brief Sub-second nanoseconds (0-999,999,999)
    std::uint32_t m_nanoseconds{};

    constexpr DateTime(std::int64_t seconds, std::uint32_t nanoseconds);

    struct Civil {
        std::int64_t year;
        std::uint32_t month;
        std::uint32_t day;
    };

    // Howard Hinnant's days_from_civil / civil_from_days algorithms
    static constexpr std::int64_t daysFromCivil(std::int64_t year, std::uint32_t month,
            std::uint32_t day);
    static constexpr Civil civilFromDays(std::int64_t days);

    static constexpr std::int64_t floorDivide(const std::int64_t value,
            const std::int64_t divisor) {
        return value / divisor - (value % divisor < 0 ? 1 : 0);
    }

    [[nodiscard]] constexpr Civil civil() const {
        return civilFromDays(floorDivide(m_seconds, 86'400));
    }

    [[nodiscard]] constexpr std::int64_t secondOfDay() const {
        return m_seconds - floorDivide(m_seconds, 86'400) * 86'400;
    }

public:
    /// @brief Constructs 1970-01-01 00:00:00
    constexpr DateTime() = default;

    [[nodiscard]] static constexpr std::variant<DateTime, Error> create(std::int32_t year,
            std::uint32_t month, std::uint32_t day, std::uint32_t hour = 0,
            std::uint32_t minute = 0, std::uint32_t second = 0, std::uint32_t nanosecond = 0);

    [[nodiscard]] static constexpr DateTime fromUnixTimestamp(std::int64_t seconds,
            std::int64_t nanoseconds = 0);

    /// @brief Returns the number of whole seconds since 1970-01-01 00:00:00
    [[nodiscard]] constexpr std::int64_t unixTimestamp() const {
        return m_seconds;
    }

    [[nodiscard]] constexpr std::int32_t year() const {
        return static_cast<std::int32_t>(civil().year);
    }
    [[nodiscard]] constexpr std::uint32_t month() const {
        return civil().month;
    }
    [[nodiscard]] constexpr std::uint32_t day() const {
        return civil().day;
    }
    [[nodiscard]] constexpr std::uint32_t hour() const {
        return static_cast<std::uint32_t>(secondOfDay() / 3600);
    }
    [[nodiscard]] constexpr std::uint32_t minute() const {
        return static_cast<std::uint32_t>(secondOfDay() / 60 % 60);
    }
    [[nodiscard]] constexpr std::uint32_t second() const {
        return static_cast<std::uint32_t>(secondOfDay() % 60);
    }
    [[nodiscard]] constexpr std::uint32_t nanosecond() const {
        return m_nanoseconds;
    }

    constexpr DateTime operator+(std::chrono::nanoseconds duration) const;

    /// @brief Returns the whole seconds elapsed since `other`, truncated toward zero.
    [[nodiscard]] constexpr std::int64_t secondsSince(const DateTime &other) const;

    constexpr bool operator<(const DateTime &other) const {
        return std::tie(m_seconds, m_nanoseconds) < std::tie(other.m_seconds, other.m_nanoseconds);
    }
    constexpr bool operator<=(const DateTime &other) const {
        return !(other < *this);
    }
    constexpr bool operator==(const DateTime &other) const {
        return m_seconds == other.m_seconds && m_nanoseconds == other.m_nanoseconds;
    }
    constexpr bool operator>=(const DateTime &other) const {
        return !(*this < other);
    }
    constexpr bool operator>(const DateTime &other) const {
        return other < *this;
    }
    constexpr bool operator!=(const DateTime &other) const {
        return !(*this == other);
    }
};

constexpr DateTime::DateTime(const std::int64_t seconds, const std::uint32_t nanoseconds)
    : m_seconds{seconds}, m_nanoseconds{nanoseconds} {}

constexpr std::int64_t DateTime::daysFromCivil(std::int64_t year, const std::uint32_t month,
        const std::uint32_t day) {
    year -= month <= 2 ? 1 : 0;
    const std::int64_t era{floorDivide(year, 400)};
    const std::int64_t yearOfEra{year - era * 400};
    const std::int64_t shiftedMonth{month > 2 ? month - 3 : month + 9};
    const std::int64_t dayOfYear{(153 * shiftedMonth + 2) / 5 + day - 1};
    const std::int64_t dayOfEra{yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear};
    return era * 146'097 + dayOfEra - 719'468;
}

constexpr DateTime::Civil DateTime::civilFromDays(std::int64_t days) {
    days += 719'468;
    const std::int64_t era{floorDivide(days, 146'097)};
    const std::int64_t dayOfEra{days - era * 146'097};
    const std::int64_t yearOfEra{
            (dayOfEra - dayOfEra / 1460 + dayOfEra / 36'524 - dayOfEra / 146'096) / 365};
    const std::int64_t dayOfYear{dayOfEra - (365 * yearOfEra + yearOfEra / 4 - yearOfEra / 100)};
    const std::int64_t shiftedMonth{(5 * dayOfYear + 2) / 153};
    const auto day{static_cast<std::uint32_t>(dayOfYear - (153 * shiftedMonth + 2) / 5 + 1)};
    const auto month{
            static_cast<std::uint32_t>(shiftedMonth < 10 ? shiftedMonth + 3 : shiftedMonth - 9)};
    return {yearOfEra + era * 400 + (month <= 2 ? 1 : 0), month, day};
}

constexpr std::variant<DateTime, DateTime::Error> DateTime::create(const std::int32_t year,
        const std::uint32_t month, const std::uint32_t day, const std::uint32_t hour,
        const std::uint32_t minute, const std::uint32_t second, const std::uint32_t nanosecond) {
    if (month < 1 || month > 12) {
        return Error::MonthInvalid;
    }

    const bool isLeapYear{(year % 4 == 0 && year % 100 != 0) || year % 400 == 0};
    constexpr std::uint32_t kDaysInMonth[]{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const std::uint32_t maxDay{month == 2 && isLeapYear ? 29 : kDaysInMonth[month - 1]};
    if (day < 1 || day > maxDay) {
        return Error::DayInvalid;
    }
    if (hour > 23) {
        return Error::HourInvalid;
    }
    if (minute > 59) {
        return Error::MinuteInvalid;
    }
    if (second > 59) {
        return Error::SecondInvalid;
    }
    if (nanosecond > 999'999'999) {
        return Error::NanosecondInvalid;
    }

    const std::int64_t days{daysFromCivil(year, month, day)};
    return DateTime{days * 86'400 + hour * 3600 + minute * 60 + second, nanosecond};
}

constexpr DateTime DateTime::fromUnixTimestamp(const std::int64_t seconds,
        const std::int64_t nanoseconds) {
    const std::int64_t carry{floorDivide(nanoseconds, 1'000'000'000)};
    return DateTime{seconds + carry,
            static_cast<std::uint32_t>(nanoseconds - carry * 1'000'000'000)};
}

constexpr DateTime DateTime::operator+(const std::chrono::nanoseconds duration) const {
    const std::int64_t totalNanoseconds{
            static_cast<std::int64_t>(m_nanoseconds) + duration.count() % 1'000'000'000};
    return fromUnixTimestamp(m_seconds + duration.count() / 1'000'000'000, totalNanoseconds);
}

constexpr std::int64_t DateTime::secondsSince(const DateTime &other) const {
    std::int64_t seconds{m_seconds - other.m_seconds};
    std::int64_t nanoseconds{static_cast<std::int64_t>(m_nanoseconds) -
            static_cast<std::int64_t>(other.m_nanoseconds)};
    if (nanoseconds < 0) {
        --seconds;
        nanoseconds += 1'000'000'000;
    }
    if (seconds < 0 && nanoseconds > 0) {
        ++seconds;
    }
    return seconds;
}

/// @brief Formats DateTime object as 'YYYY-MM-DD HH:MM:SS', followed by 3, 6, or 9 fractional
/// second digits when the time has a sub-second component
inline std::ostream &operator<<(std::ostream &out, const DateTime &dateTime) {
    // grab current ostream fill to restore after sending the date time
    const char previousFill = out.fill();

    out << std::setfill('0') << std::setw(4) << dateTime.year() << '-' << std::setw(2)
        << dateTime.month() << '-' << std::setw(2) << dateTime.day() << ' ' << std::setw(2)
        << dateTime.hour() << ':' << std::setw(2) << dateTime.minute() << ':' << std::setw(2)
        << dateTime.second();

    const std::uint32_t nanosecond{dateTime.nanosecond()};
    if (nanosecond % 1'000'000 == 0 && nanosecond != 0) {
        out << '.' << std::setw(3) << nanosecond / 1'000'000;
    } else if (nanosecond % 1'000 == 0 && nanosecond != 0) {
        out << '.' << std::setw(6) << nanosecond / 1'000;
    } else if (nanosecond != 0) {
        out << '.' << std::setw(9) << nanosecond;
    }

    out << std::setfill(previousFill);
    return out;
}

} // namespace rkg

#endif // RKG_DATE_TIME_HPP
