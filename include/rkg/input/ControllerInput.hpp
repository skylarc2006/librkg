#ifndef RKG_CONTROLLER_INPUT_HPP
#define RKG_CONTROLLER_INPUT_HPP

#include <cstdint>
#include <ostream>
#include <rkg/input/DPadButton.hpp>
#include <rkg/input/DriftFlag.hpp>
#include <rkg/input/StickInput.hpp>

namespace rkg::input {

/// @brief A controller input state which persists for a number of frames
class ControllerInput {
    bool m_accelerator{};
    bool m_brake{};
    bool m_brakeDrift{};
    DriftFlag m_driftFlag{DriftFlag::AutoDetect};
    bool m_item{};
    /// @brief Whether the (CTGP) pause button is held.
    bool m_pause{};
    /// @brief Unknown face input; mask 0xA0 in a button byte.
    bool m_unknownFaceButton{};
    DPadButton m_dpad{DPadButton::None};
    StickInput m_stick{};
    /// @brief The number of frames this input state persists for before the next one.
    std::uint32_t m_frameDuration{1};

public:
    /// @brief Constructs a neutral input lasting 1 frame (with an auto-detected drift flag)
    constexpr ControllerInput() = default;

    /// @brief `unknownFaceButton` can be safely set to false
    constexpr ControllerInput(bool accelerator, bool brake, bool brakeDrift, DriftFlag driftFlag,
            bool item, bool pause, bool unknownFaceButton, DPadButton dpad, StickInput stick,
            std::uint32_t frameDuration);

    /// @brief Returns whether both inputs have identical face button configurations (the D-Pad,
    /// stick, and frame duration are ignored)
    [[nodiscard]] constexpr bool faceButtonsEqualTo(const ControllerInput &other) const {
        return m_accelerator == other.m_accelerator && m_brake == other.m_brake &&
                m_brakeDrift == other.m_brakeDrift && m_driftFlag == other.m_driftFlag &&
                m_item == other.m_item && m_pause == other.m_pause &&
                m_unknownFaceButton == other.m_unknownFaceButton;
    }

    [[nodiscard]] constexpr bool accelerator() const {
        return m_accelerator;
    }
    constexpr void setAccelerator(const bool accelerator) {
        m_accelerator = accelerator;
    }

    [[nodiscard]] constexpr bool brake() const {
        return m_brake;
    }
    constexpr void setBrake(const bool brake) {
        m_brake = brake;
    }

    [[nodiscard]] constexpr bool brakeDrift() const {
        return m_brakeDrift;
    }
    constexpr void setBrakeDrift(const bool brakeDrift) {
        m_brakeDrift = brakeDrift;
    }

    [[nodiscard]] constexpr DriftFlag driftFlag() const {
        return m_driftFlag;
    }
    constexpr void setDriftFlag(const DriftFlag driftFlag) {
        m_driftFlag = driftFlag;
    }

    [[nodiscard]] constexpr bool item() const {
        return m_item;
    }
    constexpr void setItem(const bool item) {
        m_item = item;
    }

    [[nodiscard]] constexpr bool pause() const {
        return m_pause;
    }
    constexpr void setPause(const bool pause) {
        m_pause = pause;
    }

    [[nodiscard]] constexpr bool unknownFaceButton() const {
        return m_unknownFaceButton;
    }
    constexpr void setUnknownFaceButton(const bool unknownFaceButton) {
        m_unknownFaceButton = unknownFaceButton;
    }

    [[nodiscard]] constexpr DPadButton dpad() const {
        return m_dpad;
    }
    constexpr void setDpad(const DPadButton dpad) {
        m_dpad = dpad;
    }

    [[nodiscard]] constexpr StickInput stick() const {
        return m_stick;
    }
    constexpr void setStick(const StickInput stick) {
        m_stick = stick;
    }

    [[nodiscard]] constexpr std::uint32_t frameDuration() const {
        return m_frameDuration;
    }
    constexpr void setFrameDuration(const std::uint32_t frameDuration) {
        m_frameDuration = frameDuration;
    }

    constexpr bool operator==(const ControllerInput &other) const {
        return faceButtonsEqualTo(other) && m_dpad == other.m_dpad && m_stick == other.m_stick &&
                m_frameDuration == other.m_frameDuration;
    }
    constexpr bool operator!=(const ControllerInput &other) const {
        return !(*this == other);
    }
};

constexpr ControllerInput::ControllerInput(const bool accelerator, const bool brake,
        const bool brakeDrift, const DriftFlag driftFlag, const bool item, const bool pause,
        const bool unknownFaceButton, const DPadButton dpad, const StickInput stick,
        const std::uint32_t frameDuration)
    : m_accelerator{accelerator}, m_brake{brake}, m_brakeDrift{brakeDrift}, m_driftFlag{driftFlag},
      m_item{item}, m_pause{pause}, m_unknownFaceButton{unknownFaceButton}, m_dpad{dpad},
      m_stick{stick}, m_frameDuration{frameDuration} {}

/// @brief Formats a ControllerInput object for debugging
inline std::ostream &operator<<(std::ostream &out, const ControllerInput &input) {
    const auto boolean{[](const bool value) { return value ? "true" : "false"; }};
    return out << "ControllerInput { accelerator: " << boolean(input.accelerator())
               << ", brake: " << boolean(input.brake())
               << ", brake_drift: " << boolean(input.brakeDrift())
               << ", drift_flag: " << input.driftFlag() << ", item: " << boolean(input.item())
               << ", pause: " << boolean(input.pause())
               << ", unknown_face_button: " << boolean(input.unknownFaceButton())
               << ", dpad: " << input.dpad() << ", stick: StickInput { x: " << input.stick().x()
               << ", y: " << input.stick().y() << " }, frame_duration: " << input.frameDuration()
               << " }";
}

} // namespace rkg::input

#endif // RKG_CONTROLLER_INPUT_HPP
