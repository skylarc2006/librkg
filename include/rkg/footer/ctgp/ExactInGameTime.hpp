#ifndef RKG_EXACT_IN_GAME_TIME_HPP
#define RKG_EXACT_IN_GAME_TIME_HPP

#include <cstdint>
#include <iomanip>
#include <ostream>

namespace rkg::footer::ctgp {

/// @brief A high-precision time broken down into minutes, seconds, and picoseconds.
class ExactInGameTime {
public:
    static constexpr std::uint64_t kPicosecondsPerSecond{1'000'000'000'000};
    static constexpr std::uint64_t kPicosecondsPerMinute{60 * kPicosecondsPerSecond};
    static constexpr std::uint16_t kMaxMinutes{255};

private:
    std::uint16_t m_minutes{};
    std::uint16_t m_seconds{};
    std::uint64_t m_picoseconds{};

public:
    constexpr ExactInGameTime() = default;
    constexpr ExactInGameTime(std::uint16_t minutes, std::uint16_t seconds,
            std::uint64_t picoseconds);

    /// @brief Creates a time from a total number of picoseconds. Totals of 0 or less give a time of
    /// zero.
    [[nodiscard]] static constexpr ExactInGameTime fromPicoseconds(std::int64_t totalPicoseconds);

    [[nodiscard]] constexpr std::uint16_t minutes() const {
        return m_minutes;
    }
    [[nodiscard]] constexpr std::uint16_t seconds() const {
        return m_seconds;
    }
    /// @brief Returns the sub-second component of the time in picoseconds.
    [[nodiscard]] constexpr std::uint64_t picoseconds() const {
        return m_picoseconds;
    }

    [[nodiscard]] constexpr std::uint64_t totalPicoseconds() const {
        return m_minutes * kPicosecondsPerMinute + m_seconds * kPicosecondsPerSecond +
                m_picoseconds;
    }

    /// @brief Adds two times; the minutes wrap around past 255.
    constexpr ExactInGameTime operator+(const ExactInGameTime &other) const;
    constexpr ExactInGameTime &operator+=(const ExactInGameTime &other) {
        return *this = *this + other;
    }
};

constexpr ExactInGameTime::ExactInGameTime(const std::uint16_t minutes, const std::uint16_t seconds,
        const std::uint64_t picoseconds)
    : m_minutes{minutes}, m_seconds{seconds}, m_picoseconds{picoseconds} {}

constexpr ExactInGameTime ExactInGameTime::fromPicoseconds(const std::int64_t totalPicoseconds) {
    if (totalPicoseconds <= 0) {
        return ExactInGameTime{};
    }
    const auto total{static_cast<std::uint64_t>(totalPicoseconds)};
    const std::uint64_t totalSeconds{total / kPicosecondsPerSecond};
    const std::uint64_t minutes{totalSeconds / 60};
    return ExactInGameTime{
            static_cast<std::uint16_t>(minutes > kMaxMinutes ? kMaxMinutes : minutes),
            static_cast<std::uint16_t>(totalSeconds % 60), total % kPicosecondsPerSecond};
}

constexpr ExactInGameTime ExactInGameTime::operator+(const ExactInGameTime &other) const {
    const std::uint64_t total{totalPicoseconds() + other.totalPicoseconds()};
    const std::uint64_t totalSeconds{total / kPicosecondsPerSecond};
    return ExactInGameTime{static_cast<std::uint16_t>(totalSeconds / 60 % 256),
            static_cast<std::uint16_t>(totalSeconds % 60), total % kPicosecondsPerSecond};
}

/// @brief Formats ExactInGameTime object as 'MM:SS.pppppppppppp' (12 picosecond digits).
inline std::ostream &operator<<(std::ostream &out, const ExactInGameTime &time) {
    // grab current ostream fill to restore after sending the time
    const char previousFill = out.fill();

    out << std::setfill('0') << std::setw(2) << time.minutes() << ':' << std::setw(2)
        << time.seconds() << '.' << std::setw(12) << time.picoseconds();

    out << std::setfill(previousFill);
    return out;
}

} // namespace rkg::footer::ctgp

#endif // RKG_EXACT_IN_GAME_TIME_HPP
