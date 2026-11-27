#ifndef RKG_GHOST_TYPE_HPP
#define RKG_GHOST_TYPE_HPP

#include <cstdint>
#include <optional>
#include <ostream>
#include <string>
#include <variant>

namespace rkg::header {

enum class GhostType {
    PlayerBest = 0x01,
    WorldRecord = 0x02,
    ContinentalRecord = 0x03,
    Rival = 0x04,
    Special = 0x05,
    GhostRace = 0x06,
    Friend1 = 0x07,
    Friend2 = 0x08,
    Friend3 = 0x09,
    Friend4 = 0x0A,
    Friend5 = 0x0B,
    Friend6 = 0x0C,
    Friend7 = 0x0D,
    Friend8 = 0x0E,
    Friend9 = 0x0F,
    Friend10 = 0x10,
    Friend11 = 0x11,
    Friend12 = 0x12,
    Friend13 = 0x13,
    Friend14 = 0x14,
    Friend15 = 0x15,
    Friend16 = 0x16,
    Friend17 = 0x17,
    Friend18 = 0x18,
    Friend19 = 0x19,
    Friend20 = 0x1A,
    Friend21 = 0x1B,
    Friend22 = 0x1C,
    Friend23 = 0x1D,
    Friend24 = 0x1E,
    Friend25 = 0x1F,
    Friend26 = 0x20,
    Friend27 = 0x21,
    Friend28 = 0x22,
    Friend29 = 0x23,
    Friend30 = 0x24,
    NormalStaff = 0x25,
    ExpertStaff = 0x26,
};

enum class GhostTypeError {
    NonexistentGhostType,
};

[[nodiscard]] constexpr std::uint8_t toByte(const GhostType ghostType) {
    return static_cast<std::uint8_t>(ghostType);
}

/// @brief Converts a raw ghost type byte (0x01-0x26) into a GhostType.
[[nodiscard]] constexpr std::variant<GhostType, GhostTypeError> ghostTypeFromByte(
        const std::uint8_t byte) {
    if (byte < static_cast<std::uint8_t>(GhostType::PlayerBest) ||
            byte > static_cast<std::uint8_t>(GhostType::ExpertStaff)) {
        return GhostTypeError::NonexistentGhostType;
    }
    return static_cast<GhostType>(byte);
}

/// @brief Returns the friend ghost of the given number (1-30), if it is in range.
[[nodiscard]] constexpr std::optional<GhostType> friendGhostType(const std::uint8_t number) {
    if (number < 1 || number > 30) {
        return std::nullopt;
    }
    return static_cast<GhostType>(static_cast<std::uint8_t>(GhostType::Friend1) + number - 1);
}

/// @brief Returns the friend number (1-30) of the given ghost type, if it is a friend ghost.
[[nodiscard]] constexpr std::optional<std::uint8_t> friendNumber(const GhostType ghostType) {
    const std::uint8_t byte{toByte(ghostType)};
    if (byte < toByte(GhostType::Friend1) || byte > toByte(GhostType::Friend30)) {
        return std::nullopt;
    }
    return static_cast<std::uint8_t>(byte - toByte(GhostType::Friend1) + 1);
}

[[nodiscard]] inline std::string toString(const GhostType ghostType) {
    switch (ghostType) {
    case GhostType::PlayerBest:
        return "Player's best time";
    case GhostType::WorldRecord:
        return "World record ghost";
    case GhostType::ContinentalRecord:
        return "Continental record ghost";
    case GhostType::Rival:
        return "Rival ghost";
    case GhostType::Special:
        return "Special ghost";
    case GhostType::GhostRace:
        return "Ghost Race ghost";
    case GhostType::NormalStaff:
        return "Normal staff ghost";
    case GhostType::ExpertStaff:
        return "Expert staff ghost";
    default:
        return "Friend ghost #" + std::to_string(*friendNumber(ghostType));
    }
}

inline std::ostream &operator<<(std::ostream &out, const GhostType ghostType) {
    return out << toString(ghostType);
}

} // namespace rkg::header

#endif // RKG_GHOST_TYPE_HPP
