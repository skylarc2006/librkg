#ifndef RKG_DPAD_BUTTON_HPP
#define RKG_DPAD_BUTTON_HPP

#include <cstdint>
#include <ostream>
#include <string_view>
#include <variant>

namespace rkg::input {

/// @brief Represents every possible DPad input. Values are the nibble stored in ghost files
enum class DPadButton {
    None = 0x00,
    Up = 0x01,
    Down = 0x02,
    Left = 0x03,
    Right = 0x04,
    /// @brief Unknown DPad input; mask 0x80 in an input byte; likely unused
    Unknown = 0x08,
};

enum class DPadButtonError {
    NonexistentDPadButton,
};

/// @brief Returns the 4-bit value the DPad button is stored as in ghost files
[[nodiscard]] constexpr std::uint8_t toNibble(const DPadButton button) {
    return static_cast<std::uint8_t>(button);
}

/// @brief Converts a full DPad input byte into a DPadButton
[[nodiscard]] constexpr std::variant<DPadButton, DPadButtonError> dpadButtonFromByte(
        const std::uint8_t byte) {
    if ((byte & 0x80) != 0) {
        return DPadButton::Unknown;
    }
    const auto button{static_cast<std::uint8_t>((byte & 0x70) >> 4)};
    if (button > toNibble(DPadButton::Right)) {
        return DPadButtonError::NonexistentDPadButton;
    }
    return static_cast<DPadButton>(button);
}

[[nodiscard]] constexpr std::string_view toString(const DPadButton button) {
    switch (button) {
    case DPadButton::None:
        return "None";
    case DPadButton::Up:
        return "Up";
    case DPadButton::Down:
        return "Down";
    case DPadButton::Left:
        return "Left";
    case DPadButton::Right:
        return "Right";
    case DPadButton::Unknown:
        return "Unknown";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const DPadButton button) {
    return out << toString(button);
}

} // namespace rkg::input

#endif // RKG_DPAD_BUTTON_HPP
