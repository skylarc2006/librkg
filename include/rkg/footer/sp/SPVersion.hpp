#ifndef RKG_SP_VERSION_HPP
#define RKG_SP_VERSION_HPP

#include <cstdint>
#include <optional>
#include <ostream>
#include <vector>

namespace rkg::footer::sp {

/// @brief An MKW Service Pack version number, formatted as 'major.minor.revision' (e.g. '0.1.4').
class SPVersion {
    std::uint16_t m_major{};
    std::uint16_t m_minor{};
    std::uint16_t m_revision{};

public:
    constexpr SPVersion() = default;
    constexpr SPVersion(const std::uint16_t major, const std::uint16_t minor,
            const std::uint16_t revision)
        : m_major{major}, m_minor{minor}, m_revision{revision} {}

    /// @brief Returns every MKW-SP release consistent with an SP footer version, as several
    /// releases can share a footer version. Returns std::nullopt if the footer version is unknown.
    [[nodiscard]] static std::optional<std::vector<SPVersion>> fromFooterVersion(
            const std::uint32_t footerVersion) {
        std::vector<SPVersion> versions;
        std::uint16_t first{};
        std::uint16_t last{};
        switch (footerVersion) {
        case 0:
            first = last = 0;
            break;
        case 1:
            first = 1;
            last = 3;
            break;
        case 2:
            first = 4;
            last = 7;
            break;
        case 3:
            first = 8;
            last = 9;
            break;
        case 4:
        case 5:
            first = last = 10;
            break;
        default:
            return std::nullopt;
        }
        for (std::uint16_t revision{first}; revision <= last; ++revision) {
            versions.emplace_back(0, 1, revision);
        }
        return versions;
    }

    /// @brief Returns the SP footer version the release writes. Footer versions 4 and 5 both
    /// belong to revision 10, which always gives 4.
    [[nodiscard]] constexpr std::uint8_t toFooterVersion() const {
        if (m_revision == 0) {
            return 0;
        }
        if (m_revision <= 3) {
            return 1;
        }
        if (m_revision <= 7) {
            return 2;
        }
        if (m_revision <= 9) {
            return 3;
        }
        return 4;
    }

    [[nodiscard]] constexpr std::uint16_t majorVersion() const {
        return m_major;
    }
    [[nodiscard]] constexpr std::uint16_t minorVersion() const {
        return m_minor;
    }
    [[nodiscard]] constexpr std::uint16_t revision() const {
        return m_revision;
    }

    constexpr bool operator==(const SPVersion &other) const {
        return m_major == other.m_major && m_minor == other.m_minor &&
                m_revision == other.m_revision;
    }
    constexpr bool operator!=(const SPVersion &other) const {
        return !(*this == other);
    }
};

/// @brief Formats SPVersion object as 'major.minor.revision'.
inline std::ostream &operator<<(std::ostream &out, const SPVersion &version) {
    return out << version.majorVersion() << '.' << version.minorVersion() << '.'
               << version.revision();
}

} // namespace rkg::footer::sp

#endif // RKG_SP_VERSION_HPP
