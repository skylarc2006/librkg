#ifndef RKG_SHROOMSTRAT_HPP
#define RKG_SHROOMSTRAT_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

namespace rkg {

/// @brief Records which lap (if any) each of a ghost's three mushrooms was used on.
///
/// "Shroomstrat" is a term for the lap-by-lap distribution of mushroom usage during a race.
class Shroomstrat {
public:
    enum class Error {
        /// @brief A mushroom was used after the last lap.
        ShroomUsageInvalid,
        /// @brief The lap count is 0.
        LapCountInvalid,
    };

private:
    std::optional<std::uint16_t> m_shroom1Usage{};
    std::optional<std::uint16_t> m_shroom2Usage{};
    std::optional<std::uint16_t> m_shroom3Usage{};
    std::uint16_t m_lapCount{3};

    constexpr Shroomstrat(std::optional<std::uint16_t> shroom1Usage,
            std::optional<std::uint16_t> shroom2Usage, std::optional<std::uint16_t> shroom3Usage,
            std::uint16_t lapCount);

    static constexpr std::optional<std::uint16_t> usage(const std::uint16_t lap) {
        if (lap == 0) {
            return std::nullopt;
        }
        return lap;
    }

public:
    /// @brief Creates a shroomstrat from the lap each mushroom was used on, where 0 means the
    /// mushroom was never used.
    [[nodiscard]] static constexpr std::variant<Shroomstrat, Error> create(
            std::uint16_t shroom1Usage, std::uint16_t shroom2Usage, std::uint16_t shroom3Usage,
            std::uint16_t lapCount);

    /// @brief Returns a shroomstrat where no mushrooms were used.
    [[nodiscard]] static constexpr Shroomstrat unused(const std::uint16_t lapCount) {
        return Shroomstrat{std::nullopt, std::nullopt, std::nullopt, lapCount};
    }

    /// @brief Returns the lap the first mushroom was used on, or std::nullopt if it was unused.
    [[nodiscard]] constexpr std::optional<std::uint16_t> shroom1Usage() const {
        return m_shroom1Usage;
    }
    /// @brief Returns the lap the second mushroom was used on, or std::nullopt if it was unused.
    [[nodiscard]] constexpr std::optional<std::uint16_t> shroom2Usage() const {
        return m_shroom2Usage;
    }
    /// @brief Returns the lap the third mushroom was used on, or std::nullopt if it was unused.
    [[nodiscard]] constexpr std::optional<std::uint16_t> shroom3Usage() const {
        return m_shroom3Usage;
    }
    [[nodiscard]] constexpr std::uint16_t lapCount() const {
        return m_lapCount;
    }

    /// @brief Returns a formatted string representation of the shroomstrat (e.g. "1-1-1").
    [[nodiscard]] std::string toString() const;

    /// @brief Returns the lap each mushroom was used on as bytes, where 0 means unused.
    [[nodiscard]] constexpr std::array<std::uint8_t, 3> toRawBytes() const {
        return {static_cast<std::uint8_t>(m_shroom1Usage.value_or(0)),
                static_cast<std::uint8_t>(m_shroom2Usage.value_or(0)),
                static_cast<std::uint8_t>(m_shroom3Usage.value_or(0))};
    }

    /// @brief Returns the number of mushrooms used on each lap; index n holds the count of lap n+1.
    ///
    /// For example, {1, 0, 2} means one mushroom on lap 1, none on lap 2, and two on lap 3.
    [[nodiscard]] std::vector<std::uint16_t> toVector() const {
        std::vector<std::uint16_t> shroomstrat(m_lapCount, 0);
        for (const auto &shroom : {m_shroom1Usage, m_shroom2Usage, m_shroom3Usage}) {
            if (shroom) {
                ++shroomstrat[*shroom - 1U];
            }
        }
        return shroomstrat;
    }

    constexpr bool operator==(const Shroomstrat &other) const {
        return m_shroom1Usage == other.m_shroom1Usage && m_shroom2Usage == other.m_shroom2Usage &&
                m_shroom3Usage == other.m_shroom3Usage && m_lapCount == other.m_lapCount;
    }
    constexpr bool operator!=(const Shroomstrat &other) const {
        return !(*this == other);
    }
};

constexpr Shroomstrat::Shroomstrat(const std::optional<std::uint16_t> shroom1Usage,
        const std::optional<std::uint16_t> shroom2Usage,
        const std::optional<std::uint16_t> shroom3Usage, const std::uint16_t lapCount)
    : m_shroom1Usage{shroom1Usage}, m_shroom2Usage{shroom2Usage}, m_shroom3Usage{shroom3Usage},
      m_lapCount{lapCount} {}

constexpr std::variant<Shroomstrat, Shroomstrat::Error> Shroomstrat::create(
        const std::uint16_t shroom1Usage, const std::uint16_t shroom2Usage,
        const std::uint16_t shroom3Usage, const std::uint16_t lapCount) {
    if (lapCount == 0) {
        return Error::LapCountInvalid;
    }
    if (shroom1Usage > lapCount || shroom2Usage > lapCount || shroom3Usage > lapCount) {
        return Error::ShroomUsageInvalid;
    }
    return Shroomstrat{usage(shroom1Usage), usage(shroom2Usage), usage(shroom3Usage), lapCount};
}

/// @brief Formats Shroomstrat object as '-'-separated mushroom counts per lap, e.g. '1-0-2'.
inline std::ostream &operator<<(std::ostream &out, const Shroomstrat &shroomstrat) {
    const auto counts{shroomstrat.toVector()};
    for (std::size_t i{}; i < counts.size(); ++i) {
        if (i > 0) {
            out << '-';
        }
        out << counts[i];
    }
    return out;
}

inline std::string Shroomstrat::toString() const {
    std::stringstream oss{};
    oss << *this;
    return oss.str();
}

} // namespace rkg

#endif // RKG_SHROOMSTRAT_HPP
