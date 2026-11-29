#include "LocationTable.hpp"
#include <algorithm>
#include <rkg/header/location/Location.hpp>
#include <tuple>

namespace rkg::header::location {

namespace {

struct ArmKeyCompare {
    bool operator()(const detail::LocationArm &arm,
            const std::pair<std::uint8_t, std::uint8_t> &key) const {
        return std::tie(arm.countryId, arm.subregionId) < std::tie(key.first, key.second);
    }

    bool operator()(const std::pair<std::uint8_t, std::uint8_t> &key,
            const detail::LocationArm &arm) const {
        return std::tie(key.first, key.second) < std::tie(arm.countryId, arm.subregionId);
    }
};

bool armMatches(const detail::LocationArm &arm, const std::optional<Version> version) {
    if (arm.pattern == detail::kPatternAny) {
        return true;
    }
    if (arm.pattern == detail::kPatternNone) {
        return !version.has_value();
    }
    return version.has_value() && static_cast<std::uint8_t>(*version) == arm.pattern;
}

} // namespace

LocationFinder LocationFinder::find(const std::uint8_t countryId, const std::uint8_t subregionId,
        const std::optional<Version> version) {
    const auto [first, last]{std::equal_range(detail::kLocationArms.begin(),
            detail::kLocationArms.end(), std::pair{countryId, subregionId}, ArmKeyCompare{})};

    for (auto arm{first}; arm != last; ++arm) {
        if (armMatches(*arm, version)) {
            const Location location{arm->country,
                    *Subregion::fromIndex(arm->country, arm->subregionIndex), arm->version};
            return LocationFinder{arm->exact ? Kind::Exact : Kind::Adjusted, location};
        }
    }

    return LocationFinder{Kind::None, Location{}};
}

std::optional<Location> Location::find(const std::uint8_t countryId, const std::uint8_t subregionId,
        const std::optional<Version> version) {
    return LocationFinder::find(countryId, subregionId, version).location();
}

std::optional<Location> Location::findExact(const std::uint8_t countryId,
        const std::uint8_t subregionId, const Version version) {
    const auto result{LocationFinder::find(countryId, subregionId, version)};
    if (result.kind() != LocationFinder::Kind::Exact) {
        return std::nullopt;
    }
    return result.location();
}

std::optional<Location> Location::changeVersion(const Version version) const {
    return findExact(toByte(m_country), m_subregion.toByte(), version);
}

} // namespace rkg::header::location
