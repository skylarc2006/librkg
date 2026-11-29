#ifndef RKG_VERSION_HPP
#define RKG_VERSION_HPP

#include <ostream>
#include <string_view>

namespace rkg::header::location {

/// @brief Represents the different Wii Extended Regions versions.
enum class Version {
    /// @brief Present in the vanilla game.
    Vanilla = 0x00,
    /// @brief Wii Extended Regions v1.0
    ER10 = 0x01,
    /// @brief Wii Extended Regions v1.1
    ER11 = 0x02,
    /// @brief Wii Extended Regions v1.2
    ER12 = 0x03,
    /// @brief Wii Extended Regions v1.3
    ER13 = 0x04,
};

} // namespace rkg::header::location

#endif // RKG_VERSION_HPP
