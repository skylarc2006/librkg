#ifndef RKG_CTGP_FOOTER_HPP
#define RKG_CTGP_FOOTER_HPP

#include <array>
#include <chrono>
#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/DateTime.hpp>
#include <rkg/Shroomstrat.hpp>
#include <rkg/footer/ctgp/CTGPVersion.hpp>
#include <rkg/footer/ctgp/Category.hpp>
#include <rkg/footer/ctgp/ExactInGameTime.hpp>
#include <rkg/footer/ctgp/Region.hpp>
#include <rkg/header/InGameTime.hpp>
#include <variant>
#include <vector>

namespace rkg::footer::ctgp {

/// @brief The footer CTGP appends to its ghost files.
///
/// It stores high-precision timing, version information, RTC timestamps, pause data, and various
/// integrity/cheat-detection flags. The format is documented at
/// https://wiki.tockdom.com/wiki/CRKG_(File_Format).
class CTGPFooter {
public:
    enum class ErrorKind {
        /// @brief The footer does not end with the "CKGD" magic.
        NotCKGD,
        /// @brief The data is too short to contain a CTGP footer.
        DataLengthTooShort,
        /// @brief The data is not a full RKG file.
        NotRKGD,
        /// @brief The footer version is not one of the supported versions (1, 2, 3, 5, 6, 7).
        InvalidFooterVersion,
        /// @brief A lap split index was out of range for the recorded lap count.
        LapSplitIndexError,
        /// @brief The CORE version is not valid binary-coded decimal.
        CoreVersionInvalid,
    };

    using Error =
            std::variant<ErrorKind, CategoryError, header::InGameTime::Error, Shroomstrat::Error>;

private:
    /// @brief Length of the footer in bytes, excluding the trailing CRC-32.
    std::size_t m_length{};
    std::uint8_t m_footerVersion{};
    Category m_category{};
    /// @brief The raw category byte, kept to preserve anomalous values that map to the same
    /// Category.
    std::uint8_t m_categoryByte{};
    /// @brief The raw shortcut byte, kept to preserve anomalous values that map to the same
    /// Category.
    std::uint8_t m_shortcutByte{};
    bool m_respawns{};
    bool m_hasMiiNameReplaced{};
    bool m_hasMiiDataReplaced{};
    bool m_potentiallyCheatedGhost{};
    bool m_potentialRapidfire{};
    bool m_potentialSlowdown{};
    bool m_wentOob{};
    bool m_cannoned{};
    Shroomstrat m_shroomstrat{Shroomstrat::unused(3)};
    std::optional<bool> m_finalLapDubiousIntersection{};
    std::optional<bool> m_usbGameCubeEnabled{};
    std::optional<bool> m_myStuffUsed{};
    std::optional<bool> m_myStuffEnabled{};
    std::optional<bool> m_antiTasDeliberatelyDisabled{};
    std::chrono::milliseconds m_rtcTimePaused{};
    /// @brief The raw Wii tick counts of the RTC fields, kept so the raw data is identical to the
    /// file's.
    std::uint64_t m_rtcTimePausedTicks{};
    DateTime m_rtcRaceStart{};
    std::uint64_t m_rtcRaceStartTicks{};
    DateTime m_rtcRaceEnd{};
    std::uint64_t m_rtcRaceEndTicks{};
    std::vector<ExactInGameTime> m_exactLapTimes{};
    bool m_exactLapTimesUnreliable{};
    /// @brief The lap true time differences as their raw data (big-endian 32-bit floats)
    std::vector<std::array<std::uint8_t, 4>> m_lapTrueTimeDifferenceData{};
    std::optional<std::array<std::uint8_t, 0x0C>> m_securityDataV5{};
    std::optional<std::array<std::uint8_t, 0x04>> m_securityDataV3{};
    std::optional<Region> m_discRegion{};
    std::optional<std::vector<bool>> m_lapSplitDubiousIntersections{};
    CTGPVersion m_coreVersion{};
    std::optional<std::vector<CTGPVersion>> m_possibleReleaseVersions{};
    ExactInGameTime m_exactFinishTime{};
    bool m_exactFinishTimeUnreliable{};
    std::array<std::uint8_t, 4> m_finishTrueTimeDifferenceData{};
    std::uint64_t m_playerId{};
    std::array<std::uint8_t, 0x14> m_trackSha1{};
    std::array<std::uint8_t, 0x48> m_securityData{};
    std::optional<std::array<std::uint8_t, 0x0A>> m_antiTasSecurityData{};
    std::array<std::uint8_t, 0x14> m_ghostSha1{};
    std::vector<header::InGameTime> m_pauseTimes{};
    std::uint8_t m_lapCount{};

    CTGPFooter() = default;

public:
    /// @brief Parses the CTGP footer of a complete RKG file.
    [[nodiscard]] static std::variant<CTGPFooter, Error> createFromBytes(ByteSpan ghostData);

    /// @brief Returns the raw footer, excluding the trailing CRC-32. It is 0xE0 bytes long for
    /// footer version 7 and above, and 0xD0 bytes long otherwise.
    [[nodiscard]] std::vector<std::uint8_t> rawData() const;

    /// @brief Returns the security data block present since footer version 1.
    [[nodiscard]] const std::array<std::uint8_t, 0x48> &securityData() const {
        return m_securityData;
    }
    /// @brief Returns the security data block introduced in footer version 5.
    [[nodiscard]] const std::optional<std::array<std::uint8_t, 0x0C>> &securityDataV5() const {
        return m_securityDataV5;
    }
    /// @brief Returns the security data block introduced in footer version 3.
    [[nodiscard]] const std::optional<std::array<std::uint8_t, 0x04>> &securityDataV3() const {
        return m_securityDataV3;
    }
    /// @brief Returns the anti-TAS security data block introduced in footer version 7.
    [[nodiscard]] const std::optional<std::array<std::uint8_t, 0x0A>> &antiTasSecurityData() const {
        return m_antiTasSecurityData;
    }

    /// @brief Returns the SHA-1 of the track file the ghost was driven on.
    [[nodiscard]] const std::array<std::uint8_t, 0x14> &trackSha1() const {
        return m_trackSha1;
    }
    /// @brief Returns the SHA-1 of the full ghost file.
    [[nodiscard]] const std::array<std::uint8_t, 0x14> &ghostSha1() const {
        return m_ghostSha1;
    }
    /// @brief Overwrites the stored ghost SHA-1; Ghost keeps this up to date when saving.
    void setGhostSha1(const std::array<std::uint8_t, 0x14> &ghostSha1) {
        m_ghostSha1 = ghostSha1;
    }

    /// @brief Returns the player's unique CTGP player ID.
    [[nodiscard]] std::uint64_t playerId() const {
        return m_playerId;
    }

    /// @brief Returns the sub-millisecond-accurate finish time.
    [[nodiscard]] ExactInGameTime exactFinishTime() const {
        return m_exactFinishTime;
    }
    [[nodiscard]] bool exactFinishTimeUnreliable() const {
        return m_exactFinishTimeUnreliable;
    }
    /// @brief Returns the finish true time difference as its raw big-endian 32-bit float.
    [[nodiscard]] const std::array<std::uint8_t, 4> &finishTrueTimeDifferenceData() const {
        return m_finishTrueTimeDifferenceData;
    }

    /// @brief Returns the CTGP CORE version the ghost was driven on.
    [[nodiscard]] CTGPVersion coreVersion() const {
        return m_coreVersion;
    }
    /// @brief Returns the CTGP release versions consistent with the CORE version, or std::nullopt
    /// if the CORE version is unknown.
    [[nodiscard]] const std::optional<std::vector<CTGPVersion>> &possibleReleaseVersions() const {
        return m_possibleReleaseVersions;
    }

    /// @brief Returns whether CTGP detected a dubious split-line intersection on each lap, or
    /// std::nullopt for footer version 1.
    [[nodiscard]] std::optional<std::vector<bool>> lapSplitDubiousIntersections() const;

    /// @brief Returns the disc region, or std::nullopt for footer versions 1 and 2.
    [[nodiscard]] std::optional<Region> discRegion() const {
        return m_discRegion;
    }

    /// @brief Returns the sub-millisecond-accurate lap times.
    [[nodiscard]] std::vector<ExactInGameTime> exactLapTimes() const;

    /// @brief Returns the sub-millisecond-accurate time of the lap at the given zero-based index.
    [[nodiscard]] std::variant<ExactInGameTime, Error> exactLapTime(std::size_t index) const;

    [[nodiscard]] bool exactLapTimesUnreliable() const {
        return m_exactLapTimesUnreliable;
    }
    /// @brief Returns the raw lap true time differences, one big-endian 32-bit float per lap.
    [[nodiscard]] const std::vector<std::array<std::uint8_t, 4>> &
    lapTrueTimeDifferenceData() const {
        return m_lapTrueTimeDifferenceData;
    }

    [[nodiscard]] const DateTime &rtcRaceEnd() const {
        return m_rtcRaceEnd;
    }
    [[nodiscard]] const DateTime &rtcRaceBegins() const {
        return m_rtcRaceStart;
    }
    /// @brief Returns the total real time the game was paused during the run.
    [[nodiscard]] std::chrono::milliseconds rtcTimePaused() const {
        return m_rtcTimePaused;
    }

    /// @brief Returns the in-game times at which each pause occurred.
    [[nodiscard]] const std::vector<header::InGameTime> &pauseTimes() const {
        return m_pauseTimes;
    }

    [[nodiscard]] std::optional<bool> antiTasDeliberatelyDisabled() const {
        return m_antiTasDeliberatelyDisabled;
    }
    [[nodiscard]] std::optional<bool> myStuffEnabled() const {
        return m_myStuffEnabled;
    }
    [[nodiscard]] std::optional<bool> myStuffUsed() const {
        return m_myStuffUsed;
    }
    [[nodiscard]] std::optional<bool> usbGameCubeEnabled() const {
        return m_usbGameCubeEnabled;
    }
    [[nodiscard]] std::optional<bool> finalLapDubiousIntersection() const {
        return m_finalLapDubiousIntersection;
    }

    [[nodiscard]] Shroomstrat shroomstrat() const {
        return m_shroomstrat;
    }

    [[nodiscard]] bool cannoned() const {
        return m_cannoned;
    }
    [[nodiscard]] bool wentOob() const {
        return m_wentOob;
    }
    [[nodiscard]] bool potentialSlowdown() const {
        return m_potentialSlowdown;
    }
    [[nodiscard]] bool potentialRapidfire() const {
        return m_potentialRapidfire;
    }
    [[nodiscard]] bool potentiallyCheatedGhost() const {
        return m_potentiallyCheatedGhost;
    }
    [[nodiscard]] bool hasMiiDataReplaced() const {
        return m_hasMiiDataReplaced;
    }
    [[nodiscard]] bool hasNameReplaced() const {
        return m_hasMiiNameReplaced;
    }
    [[nodiscard]] bool respawns() const {
        return m_respawns;
    }

    [[nodiscard]] Category category() const {
        return m_category;
    }
    [[nodiscard]] std::uint8_t footerVersion() const {
        return m_footerVersion;
    }
    /// @brief Returns the length of the footer in bytes, excluding the trailing CRC-32.
    [[nodiscard]] std::size_t length() const {
        return m_length;
    }
    [[nodiscard]] bool empty() const {
        return m_length == 0;
    }

    /// @brief Returns the raw category byte, which can differ between footers with the same
    /// Category.
    [[nodiscard]] std::uint8_t categoryByte() const {
        return m_categoryByte;
    }
    /// @brief Returns the raw shortcut byte; Category only distinguishes zero from non-zero.
    [[nodiscard]] std::uint8_t shortcutByte() const {
        return m_shortcutByte;
    }

    [[nodiscard]] std::uint64_t rtcTimePausedTicks() const {
        return m_rtcTimePausedTicks;
    }
    [[nodiscard]] std::uint64_t rtcRaceStartTicks() const {
        return m_rtcRaceStartTicks;
    }
    [[nodiscard]] std::uint64_t rtcRaceEndTicks() const {
        return m_rtcRaceEndTicks;
    }
};

} // namespace rkg::footer::ctgp

#endif // RKG_CTGP_FOOTER_HPP
