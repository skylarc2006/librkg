#ifndef RKG_DRIFT_FLAG_HPP
#define RKG_DRIFT_FLAG_HPP

#include <ostream>
#include <string_view>

namespace rkg::input {

/// @brief Represents possible options of the drift flag input
enum class DriftFlag {
    /// @brief The drift flag is force-enabled for a ControllerInput
    Enabled,
    /// @brief The drift flag is force-disabled for a ControllerInput
    Disabled,
    /// @brief The drift flag is automatically set based off of the surrounding ControllerInputs
    /// when writing input data
    AutoDetect,
};

[[nodiscard]] constexpr std::string_view toString(const DriftFlag driftFlag) {
    switch (driftFlag) {
    case DriftFlag::Enabled:
        return "Enabled";
    case DriftFlag::Disabled:
        return "Disabled";
    case DriftFlag::AutoDetect:
        return "AutoDetect";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const DriftFlag driftFlag) {
    return out << toString(driftFlag);
}

} // namespace rkg::input

#endif // RKG_DRIFT_FLAG_HPP
