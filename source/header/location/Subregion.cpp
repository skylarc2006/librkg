#include "SubregionData.hpp"
#include <rkg/header/location/Subregion.hpp>

namespace rkg::header::location {

namespace {

constexpr std::size_t countryIndex(const Country country) {
    return static_cast<std::size_t>(country);
}

} // namespace

std::variant<Subregion, SubregionError> Subregion::fromBytes(const std::uint8_t countryId,
        const std::uint8_t subregionId) {
    const auto country{countryFromByte(countryId)};
    if (std::holds_alternative<CountryError>(country)) {
        return SubregionError::NonexistentCountry;
    }
    return fromByte(std::get<Country>(country), subregionId);
}

std::variant<Subregion, SubregionError> Subregion::fromByte(const Country country,
        const std::uint8_t subregionId) {
    const auto first{detail::kSubregionLookupOffsets[countryIndex(country)]};
    const auto last{detail::kSubregionLookupOffsets[countryIndex(country) + 1]};

    for (auto i{first}; i < last; ++i) {
        if (detail::kSubregionLookups[i].id == subregionId) {
            return Subregion{country, detail::kSubregionLookups[i].index};
        }
    }

    return SubregionError::NonexistentSubregion;
}

std::optional<Subregion> Subregion::fromIndex(const Country country, const std::uint8_t index) {
    const auto count{detail::kSubregionEntryOffsets[countryIndex(country) + 1] -
            detail::kSubregionEntryOffsets[countryIndex(country)]};
    if (index >= count) {
        return std::nullopt;
    }
    return Subregion{country, index};
}

std::uint8_t Subregion::toByte() const {
    return detail::kSubregionEntries[detail::kSubregionEntryOffsets[countryIndex(m_country)] +
            m_index]
            .id;
}

std::string_view Subregion::name() const {
    return detail::kSubregionEntries[detail::kSubregionEntryOffsets[countryIndex(m_country)] +
            m_index]
            .name;
}

} // namespace rkg::header::location
