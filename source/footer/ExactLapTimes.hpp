#ifndef RKG_EXACT_LAP_TIMES_HPP
#define RKG_EXACT_LAP_TIMES_HPP

#include <array>
#include <cmath>
#include <cstdint>
#include <rkg/detail/Bits.hpp>
#include <rkg/footer/ctgp/ExactInGameTime.hpp>
#include <rkg/header/InGameTime.hpp>
#include <vector>

namespace rkg::footer::detail {

/// @brief Adds two signed integers, wrapping around on overflow.
inline std::int64_t wrappingAdd(const std::int64_t lhs, const std::int64_t rhs) {
    return static_cast<std::int64_t>(
            static_cast<std::uint64_t>(lhs) + static_cast<std::uint64_t>(rhs));
}

/// @brief Subtracts two signed integers, wrapping around on overflow.
inline std::int64_t wrappingSubtract(const std::int64_t lhs, const std::int64_t rhs) {
    return static_cast<std::int64_t>(
            static_cast<std::uint64_t>(lhs) - static_cast<std::uint64_t>(rhs));
}

/// @brief Converts a true time difference (a fraction of a millisecond, in seconds) to the
/// picoseconds it adds to an in-game time.
inline std::int64_t trueTimePicoseconds(const float trueTimeDifference) {
    return rkg::detail::integerCast<std::int64_t>(
            std::floor(static_cast<double>(trueTimeDifference) * 1e+9));
}

inline std::int64_t inGameTimePicoseconds(const header::InGameTime &time) {
    return static_cast<std::int64_t>(time.totalMilliseconds()) * 1'000'000'000;
}

/// @brief Returns whether any lap's true time difference is too negative to be reliable.
inline bool lapTimesUnreliable(const std::vector<std::array<std::uint8_t, 4>> &differences) {
    for (const auto &difference : differences) {
        if (rkg::detail::floatFromBigEndian(difference.data()) < -1.0F) {
            return true;
        }
    }
    return false;
}

/// @brief Combines in-game lap times with their true time differences into exact lap times.
///
/// The lap differences add up such that their decimal portion equals the total time's, so each
/// lap subtracts the sum of the previous laps' differences.
inline std::vector<ctgp::ExactInGameTime> exactLapTimes(
        const std::vector<header::InGameTime> &lapTimes,
        const std::vector<std::array<std::uint8_t, 4>> &differences, const bool unreliable) {
    std::vector<ctgp::ExactInGameTime> exactTimes(lapTimes.size());
    std::int64_t previousSubtractions{};
    std::int64_t subtractionPicoseconds{};

    for (std::size_t i{}; i < exactTimes.size(); ++i) {
        const float difference{
                unreliable ? 0.0F : rkg::detail::floatFromBigEndian(differences[i].data())};

        std::int64_t subtraction{
                wrappingSubtract(trueTimePicoseconds(difference), previousSubtractions)};
        if (subtraction > 1'000'000'000) {
            subtraction = wrappingSubtract(subtraction, subtractionPicoseconds);
            subtractionPicoseconds = subtractionPicoseconds == 0 ? 1'000'000'000 : 0;
        }
        previousSubtractions = wrappingAdd(previousSubtractions, subtraction);

        exactTimes[i] = ctgp::ExactInGameTime::fromPicoseconds(
                wrappingAdd(inGameTimePicoseconds(lapTimes[i]), subtraction));
    }

    return exactTimes;
}

} // namespace rkg::footer::detail

#endif // RKG_EXACT_LAP_TIMES_HPP
