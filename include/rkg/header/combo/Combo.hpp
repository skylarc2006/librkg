#ifndef RKG_COMBO_HPP
#define RKG_COMBO_HPP

#include <array>
#include <cstdint>
#include <ostream>
#include <rkg/ByteSpan.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/header/combo/Character.hpp>
#include <rkg/header/combo/Transmission.hpp>
#include <rkg/header/combo/Vehicle.hpp>
#include <rkg/header/combo/WeightClass.hpp>
#include <string>
#include <variant>

namespace rkg::header::combo {

/// @brief A class representing a character/vehicle combo.
///
/// A combo is only valid when the character and vehicle share the same weight class.
class Combo {
public:
    enum class Error {
        /// @brief Mismatch between the weight class of the character and vehicle.
        IncongruentWeightClasses,
        /// @brief The vehicle ID does not correspond to a vehicle.
        InvalidVehicleId,
        /// @brief The character ID does not correspond to a character.
        InvalidCharacterId,
    };

private:
    Character m_character{};
    Vehicle m_vehicle{};

    constexpr Combo(Character character, Vehicle vehicle);

public:
    [[nodiscard]] static constexpr std::variant<Combo, Error> create(Character character,
            Vehicle vehicle);

    /// @brief Reads a combo from 2 packed bytes (header offset 0x08-0x09):
    /// ```text
    /// Byte 1: VVVVVVCC
    /// Byte 2: CCCCXXXX
    /// ```
    /// where `V` = vehicle ID bits and `C` = character ID bits.
    [[nodiscard]] static constexpr std::variant<Combo, Error> fromBytes(ByteSpan bytes);

    /// @brief Returns the combo packed into 2 bytes; see fromBytes(). The `X` bits are left as 0.
    [[nodiscard]] constexpr std::array<std::uint8_t, 2> toBytes() const;

    [[nodiscard]] std::string toString() const;

    [[nodiscard]] constexpr Character character() const {
        return m_character;
    }
    [[nodiscard]] constexpr Vehicle vehicle() const {
        return m_vehicle;
    }

    /// @brief Returns the weight class of the combo (shared by its character and vehicle).
    [[nodiscard]] constexpr WeightClass weightClass() const {
        return combo::weightClass(m_character);
    }

    /// @brief Returns the vehicle's inherent transmission (inside/outside drift).
    [[nodiscard]] constexpr Transmission transmission() const {
        return combo::transmission(m_vehicle);
    }

    constexpr bool operator==(const Combo &other) const {
        return m_character == other.m_character && m_vehicle == other.m_vehicle;
    }

    constexpr bool operator!=(const Combo &other) const {
        return !(*this == other);
    }
};

constexpr std::variant<Combo, Combo::Error> Combo::create(const Character character,
        const Vehicle vehicle) {
    if (combo::weightClass(character) != combo::weightClass(vehicle)) {
        return Error::IncongruentWeightClasses;
    }
    return Combo{character, vehicle};
}

constexpr Combo::Combo(const Character character, const Vehicle vehicle)
    : m_character{character}, m_vehicle{vehicle} {}

constexpr std::variant<Combo, Combo::Error> Combo::fromBytes(const ByteSpan bytes) {
    auto handler{detail::ByteHandler::fromBytes(bytes.first(2))};

    handler.shiftRight(2); // 00VVVVVV
    const auto vehicle{vehicleFromByte(handler.copyByte(0))};

    handler.shiftRight(2); // VVCCCCCC
    const auto character{characterFromByte(static_cast<std::uint8_t>(handler.copyByte(1) & 0x3F))};

    if (std::holds_alternative<VehicleError>(vehicle)) {
        return Error::InvalidVehicleId;
    }
    if (std::holds_alternative<CharacterError>(character)) {
        return Error::InvalidCharacterId;
    }
    return create(std::get<Character>(character), std::get<Vehicle>(vehicle));
}

constexpr std::array<std::uint8_t, 2> Combo::toBytes() const {
    const std::uint8_t vehicleId{toByte(m_vehicle)};
    const std::uint8_t characterId{toByte(m_character)};
    return {static_cast<std::uint8_t>((vehicleId << 2) | (characterId >> 4)),
            static_cast<std::uint8_t>((characterId & 0x0F) << 4)};
}

inline std::string Combo::toString() const {
    return std::string{combo::toString(m_character)}.append(" on ").append(
            combo::toString(m_vehicle));
}

/// @brief Formats Combo object as '{character} on {vehicle}'.
inline std::ostream &operator<<(std::ostream &out, const Combo &combo) {
    return out << combo.character() << " on " << combo.vehicle();
}

} // namespace rkg::header::combo

#endif // RKG_COMBO_HPP
