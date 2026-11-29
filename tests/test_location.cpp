#include "test_location.hpp"
#include <cassert>
#include <rkg/header/location/Location.hpp>

using namespace rkg::header::location;

void testLocation() {
    assert(Location{}.country() == Country::NotSet);
    assert(Location{}.subregion() == Subregion{});

    // Unknown locations don't fail
    assert(!Location::find(0xFE, 0xFE, Version::Vanilla));
    assert(!Location::find(0x00, 0x00, std::nullopt));
    assert(LocationFinder::find(0x00, 0x00, std::nullopt).kind() == LocationFinder::Kind::None);

    const auto notSet{Location::findExact(0xFF, 0xFF, Version::Vanilla)};
    assert(notSet && notSet->country() == Country::NotSet);

    const auto california{Location::find(toByte(Country::UnitedStates),
            toByte(UnitedStatesSubregion::California), std::nullopt)};
    assert(california);
    assert(california->country() == Country::UnitedStates);
    assert(california->subregion() == Subregion{UnitedStatesSubregion::California});
    assert(california->subregion().get<UnitedStatesSubregion>() ==
            UnitedStatesSubregion::California);
    assert(!california->subregion().get<JapanSubregion>());
    assert(toString(california->subregion()) == "California");

    // Exact and adjusted matches
    assert(LocationFinder::find(0x01, 0x02, Version::Vanilla).kind() ==
            LocationFinder::Kind::Exact);
    assert(LocationFinder::find(0x01, 0x02, Version::ER13).kind() ==
            LocationFinder::Kind::Adjusted);
    assert(Location::find(0x01, 0x02, Version::ER13));
    assert(!Location::findExact(0x01, 0x02, Version::ER13));
    assert(toString(Location::find(0x01, 0x01, std::nullopt)->subregion()) == "Japan");

    // A subregion renamed in a later version
    const auto orkney{Location::findExact(0x05, 0x18, Version::ER13)};
    assert(orkney && orkney->subregion() == Subregion{ScotlandSubregion::Orkney});
    const auto orkneyIslands{Location::findExact(0x05, 0x18, Version::ER11)};
    assert(orkneyIslands &&
            orkneyIslands->subregion() == Subregion{ScotlandSubregion::OrkneyIslands});
    assert(orkneyIslands->changeVersion(Version::ER13) == orkney);

    // One country ID shared by two countries in different versions
    assert(Location::findExact(0x03, 0x01, Version::ER10)->country() == Country::Bonaire);
    assert(Location::findExact(0x03, 0x01, Version::ER11)->country() ==
            Country::CaribbeanNetherlands);
    assert(std::get<Country>(countryFromByte(0x03)) == Country::Bonaire);
    assert(toByte(Country::CaribbeanNetherlands) == 0x03);
    assert(std::holds_alternative<CountryError>(countryFromByte(0x00)));

    assert(toString(Country::NotSet) == "Not Set");
    assert(toString(Country::SaintHelenaAscensionAndTristanDaCunha) ==
            "Saint Helena, Ascension and Tristan da Cunha");
    assert(toString(Subregion{Country::Bonaire}) == "Bonaire");

    assert(std::get<ScotlandSubregion>(subregionFromByte<ScotlandSubregion>(0x18)) ==
            ScotlandSubregion::OrkneyIslands);
    assert(std::holds_alternative<SubregionError>(subregionFromByte<JapanSubregion>(0x00)));
    assert(std::get<Subregion>(Subregion::fromBytes(0x01, 0x02)) ==
            Subregion{JapanSubregion::Tokyo});
}
