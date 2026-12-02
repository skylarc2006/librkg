#ifndef RKG_SP_FOOTER_HPP
#define RKG_SP_FOOTER_HPP

#include <array>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/Shroomstrat.hpp>
#include <rkg/footer/ctgp/ExactInGameTime.hpp>
#include <rkg/footer/sp/SPVersion.hpp>
#include <variant>
#include <vector>

namespace rkg::footer::sp {

/// @brief The footer MKW Service Pack appends to its ghost files.
///
/// It stores high-precision timing, version information, the track hash, the shroomstrat, and
/// various gameplay flags. Fields introduced in later footer versions are std::nullopt for earlier
/// versions.
class SPFooter {
public:
    enum class ErrorKind {
        /// @brief The footer does not end with the "SPGD" magic.
        NotSPGD,
        /// @brief The data is not a full RKG file.
        NotRKGD,
        /// @brief The data is too short to contain an SP footer.
        DataLengthTooShort,
        /// @brief The footer version is above the latest supported version (5).
        InvalidFooterVersion,
        /// @brief The lap count is 0 or above 11.
        LapSplitIndexError,
    };

    using Error = std::variant<ErrorKind, Shroomstrat::Error>;

private:
    std::uint32_t m_footerVersion{};
    std::optional<std::vector<SPVersion>> m_possibleSpVersions{};
    std::array<std::uint8_t, 0x14> m_trackSha1{};
    ctgp::ExactInGameTime m_exactFinishTime{};
    bool m_exactFinishTimeUnreliable{};
    std::vector<ctgp::ExactInGameTime> m_exactLapTimes{};
    bool m_exactLapTimesUnreliable{};
    std::vector<std::array<std::uint8_t, 4>> m_lapTrueTimeDifferenceData{};
    bool m_is200cc{};
    bool m_hasUltraShortcut{};
    bool m_hasHorizontalWallGlitch{};
    bool m_hasWallride{};
    std::optional<Shroomstrat> m_shroomstrat{};
    std::optional<bool> m_isVanillaModeEnabled{};
    std::optional<bool> m_hasSimplifiedControls{};
    std::optional<bool> m_setInMirror{};
    /// @brief Length of the footer in bytes, excluding the trailing CRC-32.
    std::uint32_t m_length{};
    std::uint8_t m_lapCount{};

    SPFooter() = default;

public:
    /// @brief Parses the SP footer of a complete RKG file.
    [[nodiscard]] static std::variant<SPFooter, Error> createFromBytes(ByteSpan ghostData);

    /// @brief Returns the raw footer, excluding the trailing CRC-32.
    [[nodiscard]] std::vector<std::uint8_t> rawData() const;

    [[nodiscard]] std::uint32_t footerVersion() const {
        return m_footerVersion;
    }
    /// @brief Returns the MKW-SP releases consistent with the footer version, or std::nullopt if
    /// the footer version is unknown.
    [[nodiscard]] const std::optional<std::vector<SPVersion>> &possibleSpVersions() const {
        return m_possibleSpVersions;
    }

    /// @brief Returns the SHA-1 of the track file the ghost was driven on.
    [[nodiscard]] const std::array<std::uint8_t, 0x14> &trackSha1() const {
        return m_trackSha1;
    }

    /// @brief Returns the sub-millisecond-accurate finish time, the sum of the exact lap times.
    [[nodiscard]] ctgp::ExactInGameTime exactFinishTime() const {
        return m_exactFinishTime;
    }
    [[nodiscard]] bool exactFinishTimeUnreliable() const {
        return m_exactFinishTimeUnreliable;
    }

    /// @brief Returns the sub-millisecond-accurate lap times.
    [[nodiscard]] std::vector<ctgp::ExactInGameTime> exactLapTimes() const;

    /// @brief Returns the sub-millisecond-accurate time of the lap at the given zero-based index.
    [[nodiscard]] std::variant<ctgp::ExactInGameTime, Error> exactLapTime(std::size_t index) const;

    [[nodiscard]] bool exactLapTimesUnreliable() const {
        return m_exactLapTimesUnreliable;
    }
    /// @brief Returns the raw lap true time differences, one big-endian 32-bit float per lap.
    [[nodiscard]] const std::vector<std::array<std::uint8_t, 4>> &
    lapTrueTimeDifferenceData() const {
        return m_lapTrueTimeDifferenceData;
    }

    [[nodiscard]] bool is200cc() const {
        return m_is200cc;
    }
    [[nodiscard]] bool hasUltraShortcut() const {
        return m_hasUltraShortcut;
    }
    [[nodiscard]] bool hasHorizontalWallGlitch() const {
        return m_hasHorizontalWallGlitch;
    }
    [[nodiscard]] bool hasWallride() const {
        return m_hasWallride;
    }

    /// @brief Returns the shroomstrat, or std::nullopt for footer version 0.
    [[nodiscard]] std::optional<Shroomstrat> shroomstrat() const {
        return m_shroomstrat;
    }
    /// @brief Returns whether vanilla mode was enabled, or std::nullopt for footer versions
    /// below 3.
    [[nodiscard]] std::optional<bool> isVanillaModeEnabled() const {
        return m_isVanillaModeEnabled;
    }
    /// @brief Returns whether simplified controls were enabled, or std::nullopt for footer versions
    /// below 4.
    [[nodiscard]] std::optional<bool> hasSimplifiedControls() const {
        return m_hasSimplifiedControls;
    }
    /// @brief Returns whether the run was set in mirror mode, or std::nullopt for footer versions
    /// below 5.
    [[nodiscard]] std::optional<bool> setInMirror() const {
        return m_setInMirror;
    }

    /// @brief Returns the length of the footer in bytes, excluding the trailing CRC-32.
    [[nodiscard]] std::size_t length() const {
        return m_length;
    }
    [[nodiscard]] bool empty() const {
        return m_length == 0;
    }
};

} // namespace rkg::footer::sp

#endif // RKG_SP_FOOTER_HPP
