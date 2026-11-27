#ifndef RKG_WEIGHT_CLASS_HPP
#define RKG_WEIGHT_CLASS_HPP

#include <ostream>
#include <rkg/header/combo/Character.hpp>
#include <rkg/header/combo/Vehicle.hpp>
#include <string_view>

namespace rkg::header::combo {

/// @brief Represents the different weight classes of characters/vehicles.
enum class WeightClass {
    Small,
    Medium,
    Large,
};

/// @brief Returns the weight class of the given character.
constexpr WeightClass weightClass(const Character character) {
    switch (character) {
    case Character::BabyMario:
    case Character::BabyLuigi:
    case Character::BabyPeach:
    case Character::BabyDaisy:
    case Character::Toad:
    case Character::Toadette:
    case Character::KoopaTroopa:
    case Character::DryBones:
    case Character::SmallMii:
    case Character::SmallMiiOutfitAFemale:
    case Character::SmallMiiOutfitAMale:
    case Character::SmallMiiOutfitBFemale:
    case Character::SmallMiiOutfitBMale:
    case Character::SmallMiiOutfitCFemale:
    case Character::SmallMiiOutfitCMale:
        return WeightClass::Small;
    case Character::Mario:
    case Character::Luigi:
    case Character::Peach:
    case Character::MenuPeach:
    case Character::Daisy:
    case Character::MenuDaisy:
    case Character::Yoshi:
    case Character::Birdo:
    case Character::DiddyKong:
    case Character::BowserJr:
    case Character::MediumMii:
    case Character::MediumMiiOutfitAFemale:
    case Character::MediumMiiOutfitAMale:
    case Character::MediumMiiOutfitBFemale:
    case Character::MediumMiiOutfitBMale:
    case Character::MediumMiiOutfitCFemale:
    case Character::MediumMiiOutfitCMale:
        return WeightClass::Medium;
    default:
        return WeightClass::Large;
    }
}

/// @brief Returns the weight class of the given vehicle.
constexpr WeightClass weightClass(const Vehicle vehicle) {
    switch (vehicle) {
    case Vehicle::StandardKartS:
    case Vehicle::BoosterSeat:
    case Vehicle::MiniBeast:
    case Vehicle::CheepCharger:
    case Vehicle::TinyTitan:
    case Vehicle::BlueFalcon:
    case Vehicle::StandardBikeS:
    case Vehicle::BulletBike:
    case Vehicle::BitBike:
    case Vehicle::Quacker:
    case Vehicle::Magikruiser:
    case Vehicle::JetBubble:
        return WeightClass::Small;
    case Vehicle::StandardKartM:
    case Vehicle::ClassicDragster:
    case Vehicle::WildWing:
    case Vehicle::SuperBlooper:
    case Vehicle::Daytripper:
    case Vehicle::Sprinter:
    case Vehicle::StandardBikeM:
    case Vehicle::MachBike:
    case Vehicle::Sugarscoot:
    case Vehicle::ZipZip:
    case Vehicle::Sneakster:
    case Vehicle::DolphinDasher:
        return WeightClass::Medium;
    default:
        return WeightClass::Large;
    }
}

} // namespace rkg::header::combo

#endif // RKG_WEIGHT_CLASS_HPP
