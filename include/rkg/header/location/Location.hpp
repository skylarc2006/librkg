#ifndef RKG_LOCATION_HPP
#define RKG_LOCATION_HPP

#include <cstdint>
#include <optional>
#include <rkg/header/location/Country.hpp>
#include <rkg/header/location/Subregion.hpp>
#include <rkg/header/location/Version.hpp>

namespace rkg::header::location {

/// @brief Represents a player's geographic location as recorded in the ghost file header,
/// consisting of a country, subregion, and Extended Regions version.
class Location {
    Country m_country{Country::NotSet};
    Subregion m_subregion{};
    Version m_version{Version::Vanilla};

public:
    /// @brief Constructs a location with no country or subregion set.
    constexpr Location() = default;
    constexpr Location(Country country, Subregion subregion, Version version);

    [[nodiscard]] constexpr Country country() const {
        return m_country;
    }
    [[nodiscard]] constexpr Subregion subregion() const {
        return m_subregion;
    }
    [[nodiscard]] constexpr Version version() const {
        return m_version;
    }

    /// @brief Looks up a location by country ID, subregion ID, and optional Extended Regions
    /// version.
    ///
    /// Returns both exact matches and matches found under a different (or no) version.
    [[nodiscard]] static std::optional<Location> find(std::uint8_t countryId,
            std::uint8_t subregionId, std::optional<Version> version);

    /// @brief Looks up a location by country ID, subregion ID, and exact Extended Regions version.
    ///
    /// Only returns a location when it exists in exactly the given version.
    [[nodiscard]] static std::optional<Location> findExact(std::uint8_t countryId,
            std::uint8_t subregionId, Version version);

    /// @brief Returns this location's country and subregion under a different version, if an
    /// exact match exists in that version.
    [[nodiscard]] std::optional<Location> changeVersion(Version version) const;

    constexpr bool operator==(const Location &other) const {
        return m_country == other.m_country && m_subregion == other.m_subregion &&
                m_version == other.m_version;
    }

    constexpr bool operator!=(const Location &other) const {
        return !(*this == other);
    }
};

constexpr Location::Location(const Country country, const Subregion subregion,
        const Version version)
    : m_country{country}, m_subregion{subregion}, m_version{version} {}

/// @brief The result of looking up a country/subregion/version combination in the location table.
class LocationFinder {
public:
    enum class Kind {
        /// @brief A location was found matching the requested version exactly.
        Exact,
        /// @brief A location was found, but under a different version than requested (or no
        /// version was requested).
        Adjusted,
        /// @brief No location matches the given country and subregion IDs.
        None,
    };

private:
    Kind m_kind{Kind::None};
    Location m_location{};

    constexpr LocationFinder(Kind kind, Location location);

public:
    [[nodiscard]] static LocationFinder find(std::uint8_t countryId, std::uint8_t subregionId,
            std::optional<Version> version);

    [[nodiscard]] constexpr Kind kind() const {
        return m_kind;
    }

    /// @brief Returns the found location, or std::nullopt if the kind is Kind::None.
    [[nodiscard]] constexpr std::optional<Location> location() const {
        if (m_kind == Kind::None) {
            return std::nullopt;
        }
        return m_location;
    }
};

constexpr LocationFinder::LocationFinder(const Kind kind, const Location location)
    : m_kind{kind}, m_location{location} {}

} // namespace rkg::header::location

#endif // RKG_LOCATION_HPP
