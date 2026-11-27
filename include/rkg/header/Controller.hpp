#ifndef RKG_CONTROLLER_HPP
#define RKG_CONTROLLER_HPP

#include <cstdint>
#include <ostream>
#include <string_view>
#include <variant>

namespace rkg::header {

/// @brief The input controller used to record a Mario Kart Wii ghost.
enum class Controller {
    WiiWheel = 0x00,
    Nunchuk = 0x01,
    Classic = 0x02,
    GameCube = 0x03,
};

enum class ControllerError {
    NonexistentControllerId,
};

[[nodiscard]] constexpr std::uint8_t toByte(const Controller controller) {
    return static_cast<std::uint8_t>(controller);
}

/// @brief Converts a raw controller ID (0-3) into a Controller.
[[nodiscard]] constexpr std::variant<Controller, ControllerError> controllerFromByte(
        const std::uint8_t byte) {
    if (byte > static_cast<std::uint8_t>(Controller::GameCube)) {
        return ControllerError::NonexistentControllerId;
    }
    return static_cast<Controller>(byte);
}

[[nodiscard]] constexpr std::string_view toString(const Controller controller) {
    switch (controller) {
    case Controller::WiiWheel:
        return "Wii Wheel";
    case Controller::Nunchuk:
        return "Nunchuk";
    case Controller::Classic:
        return "Classic";
    case Controller::GameCube:
        return "Gamecube";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const Controller controller) {
    return out << toString(controller);
}

} // namespace rkg::header

#endif // RKG_CONTROLLER_HPP
