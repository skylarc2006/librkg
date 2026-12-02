#ifndef RKG_CTGP_VERSION_HPP
#define RKG_CTGP_VERSION_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <ostream>
#include <rkg/ByteSpan.hpp>
#include <sstream>
#include <variant>
#include <vector>

namespace rkg::footer::ctgp {

/// @brief A CTGP version number, formatted as 'major.minor.revision', followed by '-subrevision'
/// when a subrevision is present (e.g. '1.03.1066-9').
class CTGPVersion {
public:
    enum class Error {
        /// @brief A byte of a CORE version is not a valid binary-coded decimal value.
        CoreVersionInvalid,
    };

private:
    std::uint16_t m_major{};
    std::uint16_t m_minor{};
    std::uint16_t m_revision{};
    std::optional<std::uint16_t> m_subrevision{};

public:
    constexpr CTGPVersion() = default;
    constexpr CTGPVersion(std::uint16_t major, std::uint16_t minor, std::uint16_t revision,
            std::optional<std::uint16_t> subrevision);

    /// @brief Returns every CTGP release version consistent with a 4-byte CORE version, as several
    /// releases can share a CORE version. Returns std::nullopt if the CORE version is unknown.
    [[nodiscard]] static std::optional<std::vector<CTGPVersion>> releaseVersionsFromBytes(
            ByteSpan bytes);

    /// @brief Reads a CORE version from 4 binary-coded decimal bytes: the major version, the minor
    /// version, and two bytes forming the revision. No subrevision is set.
    [[nodiscard]] static std::variant<CTGPVersion, Error> coreFromBytes(ByteSpan bytes);

    /// @brief Returns the 4-byte binary-coded decimal CORE version; see coreFromBytes().
    [[nodiscard]] std::array<std::uint8_t, 4> toCoreBytes() const;

    [[nodiscard]] constexpr std::uint16_t majorVersion() const {
        return m_major;
    }
    [[nodiscard]] constexpr std::uint16_t minorVersion() const {
        return m_minor;
    }
    [[nodiscard]] constexpr std::uint16_t revision() const {
        return m_revision;
    }
    [[nodiscard]] constexpr std::optional<std::uint16_t> subrevision() const {
        return m_subrevision;
    }

    constexpr bool operator==(const CTGPVersion &other) const {
        return m_major == other.m_major && m_minor == other.m_minor &&
                m_revision == other.m_revision && m_subrevision == other.m_subrevision;
    }
    constexpr bool operator!=(const CTGPVersion &other) const {
        return !(*this == other);
    }
};

constexpr CTGPVersion::CTGPVersion(const std::uint16_t major, const std::uint16_t minor,
        const std::uint16_t revision, const std::optional<std::uint16_t> subrevision)
    : m_major{major}, m_minor{minor}, m_revision{revision}, m_subrevision{subrevision} {}

std::ostream &operator<<(std::ostream &out, const CTGPVersion &version);

inline std::string toString(const CTGPVersion &version) {
    std::ostringstream oss{};
    oss << version;
    return oss.str();
}

} // namespace rkg::footer::ctgp

#endif // RKG_CTGP_VERSION_HPP
