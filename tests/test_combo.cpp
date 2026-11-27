#include "test_combo.hpp"
#include <cassert>
#include <rkg/header/combo/Combo.hpp>
#include <variant>

using namespace rkg::header::combo;

static void testComboCreate() {
    assert(std::holds_alternative<Combo>(
            Combo::create(Character::FunkyKong, Vehicle::FlameRunner)));
    assert(std::holds_alternative<Combo>(Combo::create(Character::Mario, Vehicle::SuperBlooper)));
    assert(std::holds_alternative<Combo>(Combo::create(Character::BabyDaisy, Vehicle::BulletBike)));
    assert(std::holds_alternative<Combo>(Combo::create(Character::BabyMario, Vehicle::BulletBike)));
    assert(std::holds_alternative<Combo>(Combo::create(Character::Mario, Vehicle::MachBike)));

    const auto combo{std::get<Combo>(Combo::create(Character::KingBoo, Vehicle::WarioBike))};
    assert(combo.character() == Character::KingBoo);
    assert(combo.vehicle() == Vehicle::WarioBike);

    assert(std::holds_alternative<Combo::Error>(Combo::create(Character::Toad, Vehicle::MachBike)));
    assert(std::holds_alternative<Combo::Error>(
            Combo::create(Character::Yoshi, Vehicle::FlameFlyer)));
    assert(std::holds_alternative<Combo::Error>(
            Combo::create(Character::KingBoo, Vehicle::BulletBike)));
    assert(std::get<Combo::Error>(Combo::create(Character::Mario, Vehicle::WarioBike)) ==
            Combo::Error::IncongruentWeightClasses);
}

static void testComboBytes() {
    const auto combo{std::get<Combo>(Combo::create(Character::KingBoo, Vehicle::WarioBike))};
    const auto bytes{combo.toBytes()};
    assert(std::get<Combo>(Combo::fromBytes(bytes)) == combo);

    // vehicle 0x3F does not exist
    constexpr std::array<std::uint8_t, 2> kInvalidVehicle{0xFC, 0x00};
    assert(std::get<Combo::Error>(Combo::fromBytes(kInvalidVehicle)) ==
            Combo::Error::InvalidVehicleId);
    // character 0x3F does not exist
    constexpr std::array<std::uint8_t, 2> kInvalidCharacter{0x03, 0xF0};
    assert(std::get<Combo::Error>(Combo::fromBytes(kInvalidCharacter)) ==
            Combo::Error::InvalidCharacterId);
}

static void testComboProperties() {
    assert(std::get<Combo>(Combo::create(Character::KingBoo, Vehicle::WarioBike)).toString() ==
            "King Boo on Wario Bike");
    assert(toString(Transmission::Inside) == "Inside Drift");

    assert(weightClass(Vehicle::Sneakster) == WeightClass::Medium);
    assert(weightClass(Vehicle::Spear) == WeightClass::Large);
    assert(std::get<Combo>(Combo::create(Character::Daisy, Vehicle::MachBike)).transmission() ==
            Transmission::Inside);
    assert(transmission(Vehicle::WarioBike) == Transmission::Outside);
    assert(isBike(Vehicle::StandardBikeS));
    assert(!isBike(Vehicle::Honeycoupe));
    assert(isImpossible(Character::MenuPeach));
    assert(isImpossible(Character::SmallMii));
    assert(isImpossible(Character::LargeMiiOutfitCFemale));
    assert(std::holds_alternative<CharacterError>(characterFromByte(0x30)));
    assert(std::holds_alternative<VehicleError>(vehicleFromByte(0x24)));
}

void testCombo() {
    testComboCreate();
    testComboBytes();
    testComboProperties();
}
