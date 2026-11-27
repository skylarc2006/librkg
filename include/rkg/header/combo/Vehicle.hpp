#ifndef RKG_VEHICLE_HPP
#define RKG_VEHICLE_HPP

#include <cstdint>
#include <ostream>
#include <rkg/header/combo/Transmission.hpp>
#include <string_view>
#include <variant>

namespace rkg::header::combo {

enum class Vehicle {
    StandardKartS = 0x00,
    StandardKartM = 0x01,
    StandardKartL = 0x02,
    BoosterSeat = 0x03,
    ClassicDragster = 0x04,
    Offroader = 0x05,
    MiniBeast = 0x06,
    WildWing = 0x07,
    FlameFlyer = 0x08,
    CheepCharger = 0x09,
    SuperBlooper = 0x0A,
    PiranhaProwler = 0x0B,
    TinyTitan = 0x0C,
    Daytripper = 0x0D,
    Jetsetter = 0x0E,
    BlueFalcon = 0x0F,
    Sprinter = 0x10,
    Honeycoupe = 0x11,
    StandardBikeS = 0x12,
    StandardBikeM = 0x13,
    StandardBikeL = 0x14,
    BulletBike = 0x15,
    MachBike = 0x16,
    FlameRunner = 0x17,
    BitBike = 0x18,
    Sugarscoot = 0x19,
    WarioBike = 0x1A,
    Quacker = 0x1B,
    ZipZip = 0x1C,
    ShootingStar = 0x1D,
    Magikruiser = 0x1E,
    Sneakster = 0x1F,
    Spear = 0x20,
    JetBubble = 0x21,
    DolphinDasher = 0x22,
    Phantom = 0x23,
};

enum class VehicleError {
    NonexistentVehicleId,
};

[[nodiscard]] constexpr std::uint8_t toByte(const Vehicle vehicle) {
    return static_cast<std::uint8_t>(vehicle);
}

/// @brief Converts a raw vehicle ID (0x00-0x23) into a Vehicle.
[[nodiscard]] constexpr std::variant<Vehicle, VehicleError> vehicleFromByte(
        const std::uint8_t byte) {
    if (byte > toByte(Vehicle::Phantom)) {
        return VehicleError::NonexistentVehicleId;
    }
    return static_cast<Vehicle>(byte);
}

/// @brief Returns whether the vehicle is a bike (as opposed to a kart).
[[nodiscard]] constexpr bool isBike(const Vehicle vehicle) {
    return toByte(vehicle) >= toByte(Vehicle::StandardBikeS);
}

/// @brief Returns the vehicle's transmission (inside/outside drift).
[[nodiscard]] constexpr Transmission transmission(const Vehicle vehicle) {
    switch (vehicle) {
    case Vehicle::BulletBike:
    case Vehicle::Quacker:
    case Vehicle::Magikruiser:
    case Vehicle::MachBike:
    case Vehicle::Sneakster:
    case Vehicle::FlameRunner:
    case Vehicle::Spear:
    case Vehicle::DolphinDasher:
    case Vehicle::JetBubble:
        return Transmission::Inside;
    default:
        return Transmission::Outside;
    }
}

[[nodiscard]] constexpr std::string_view toString(const Vehicle vehicle) {
    switch (vehicle) {
    case Vehicle::StandardKartS:
        return "Standard Kart S";
    case Vehicle::StandardKartM:
        return "Standard Kart M";
    case Vehicle::StandardKartL:
        return "Standard Kart L";
    case Vehicle::BoosterSeat:
        return "Booster Seat";
    case Vehicle::ClassicDragster:
        return "Classic Dragster";
    case Vehicle::Offroader:
        return "Offroader";
    case Vehicle::MiniBeast:
        return "Mini Beast";
    case Vehicle::WildWing:
        return "Wild Wing";
    case Vehicle::FlameFlyer:
        return "Flame Flyer";
    case Vehicle::CheepCharger:
        return "Cheep Charger";
    case Vehicle::SuperBlooper:
        return "Super Blooper";
    case Vehicle::PiranhaProwler:
        return "Piranha Prowler";
    case Vehicle::TinyTitan:
        return "Tiny Titan";
    case Vehicle::Daytripper:
        return "Daytripper";
    case Vehicle::Jetsetter:
        return "Jetsetter";
    case Vehicle::BlueFalcon:
        return "Blue Falcon";
    case Vehicle::Sprinter:
        return "Sprinter";
    case Vehicle::Honeycoupe:
        return "Honeycoupe";
    case Vehicle::StandardBikeS:
        return "Standard Bike S";
    case Vehicle::StandardBikeM:
        return "Standard Bike M";
    case Vehicle::StandardBikeL:
        return "Standard Bike L";
    case Vehicle::BulletBike:
        return "Bullet Bike";
    case Vehicle::MachBike:
        return "Mach Bike";
    case Vehicle::FlameRunner:
        return "Flame Runner";
    case Vehicle::BitBike:
        return "Bit Bike";
    case Vehicle::Sugarscoot:
        return "Sugarscoot";
    case Vehicle::WarioBike:
        return "Wario Bike";
    case Vehicle::Quacker:
        return "Quacker";
    case Vehicle::ZipZip:
        return "Zip Zip";
    case Vehicle::ShootingStar:
        return "Shooting Star";
    case Vehicle::Magikruiser:
        return "Magikruiser";
    case Vehicle::Sneakster:
        return "Sneakster";
    case Vehicle::Spear:
        return "Spear";
    case Vehicle::JetBubble:
        return "Jet Bubble";
    case Vehicle::DolphinDasher:
        return "Dolphin Dasher";
    case Vehicle::Phantom:
        return "Phantom";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const Vehicle vehicle) {
    return out << toString(vehicle);
}

} // namespace rkg::header::combo

#endif // RKG_VEHICLE_HPP
