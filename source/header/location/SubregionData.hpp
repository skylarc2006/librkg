#ifndef RKG_SUBREGION_DATA_HPP
#define RKG_SUBREGION_DATA_HPP

#include <array>
#include <cstdint>
#include <rkg/header/location/Country.hpp>
#include <string_view>

namespace rkg::header::location::detail {

struct SubregionEntry {
    std::uint8_t id;
    std::string_view name;
};

struct SubregionLookup {
    std::uint8_t id;
    std::uint8_t index;
};

extern const std::array<SubregionEntry, 3618> kSubregionEntries;
/// @brief Offset of each country's first entry in kSubregionEntries, indexed by Country
extern const std::array<std::uint16_t, kCountryCount + 1> kSubregionEntryOffsets;
extern const std::array<SubregionLookup, 3510> kSubregionLookups;
/// @brief Offset of each country's first lookup in kSubregionLookups, indexed by Country
extern const std::array<std::uint16_t, kCountryCount + 1> kSubregionLookupOffsets;

} // namespace rkg::header::location::detail

#endif // RKG_SUBREGION_DATA_HPP
