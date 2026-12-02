#include "../ExactLapTimes.hpp"
#include <cmath>
#include <rkg/detail/Bits.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/detail/Sha1.hpp>
#include <rkg/footer/ctgp/CTGPFooter.hpp>
#include <rkg/input/Yaz1.hpp>

namespace rkg::footer::ctgp {

namespace {

constexpr std::size_t kMinimumLength{0xD0};
constexpr std::size_t kVersion7Length{0xE0};
constexpr std::size_t kMaxLapCount{10};
/// @brief The Wii's timer runs at 60.75 MHz.
constexpr double kTicksPerSecond{60'750'000.0};
/// @brief 2000-01-01 00:00:00, the epoch of the Wii's clock.
constexpr std::int64_t kWiiEpoch{946'684'800};

DateTime dateTimeFromTicks(const std::uint64_t ticks) {
    const double totalSeconds{static_cast<double>(ticks) / kTicksPerSecond};
    const auto totalNanoseconds{rkg::detail::integerCast<std::int64_t>(totalSeconds * 1e+9)};
    return DateTime::fromUnixTimestamp(kWiiEpoch) + std::chrono::nanoseconds{totalNanoseconds};
}

std::chrono::milliseconds durationFromTicks(const std::uint64_t ticks) {
    const double totalSeconds{static_cast<double>(ticks) / kTicksPerSecond};
    return std::chrono::milliseconds{
            rkg::detail::integerCast<std::int64_t>(totalSeconds * 1'000.0)};
}

template <std::size_t N>
std::array<std::uint8_t, N> copyBytes(const ByteSpan bytes) {
    std::array<std::uint8_t, N> result{};
    for (std::size_t i{}; i < N && i < bytes.size(); ++i) {
        result[i] = bytes[i];
    }
    return result;
}

template <std::size_t N>
void writeBytes(std::vector<std::uint8_t> &data, const std::size_t offset,
        const std::array<std::uint8_t, N> &bytes) {
    for (std::size_t i{}; i < N; ++i) {
        data[offset + i] = bytes[i];
    }
}

/// @brief Returns whether a face button byte has CTGP's pause bit (0x40) set.
constexpr bool containsCtgpPause(const std::uint8_t buttons) {
    return (buttons & 0x40) != 0;
}

} // namespace

std::variant<CTGPFooter, CTGPFooter::Error> CTGPFooter::createFromBytes(const ByteSpan ghostData) {
    // Minimum ~0x96 bytes for the RKG file, 0xD0 for the CTGP footer, and 4 for the file CRC-32
    if (ghostData.size() < 0x16A) {
        return ErrorKind::DataLengthTooShort;
    }

    CTGPFooter footer{};
    footer.m_ghostSha1 = rkg::detail::computeSha1(ghostData);

    const ByteSpan data{ghostData.first(ghostData.size() - 0x04)};
    const std::size_t end{data.size()};
    const auto at{
            [&data, end](const std::size_t offsetFromEnd) { return data[end - offsetFromEnd]; }};
    const auto fromEnd{[&data, end](const std::size_t offsetFromEnd, const std::size_t count) {
        return data.subspan(end - offsetFromEnd, count);
    }};

    if (!data.first(4).equals(magic("RKGD"))) {
        return ErrorKind::NotRKGD;
    }
    if (!data.last(4).equals(magic("CKGD"))) {
        return ErrorKind::NotCKGD;
    }

    footer.m_length = rkg::detail::readBigEndian<std::uint32_t>(fromEnd(0x08, 4).data());
    if (footer.m_length < kMinimumLength || footer.m_length > end - 0x88 - 0x08) {
        return ErrorKind::DataLengthTooShort;
    }

    footer.m_footerVersion = at(0x09);
    switch (footer.m_footerVersion) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
        break;
    default:
        return ErrorKind::InvalidFooterVersion;
    }
    const std::uint8_t version{footer.m_footerVersion};

    footer.m_categoryByte = at(0x0A);
    footer.m_shortcutByte = at(0x0C);
    const auto category{categoryFromBytes(footer.m_categoryByte, footer.m_shortcutByte)};
    if (std::holds_alternative<CategoryError>(category)) {
        return std::get<CategoryError>(category);
    }
    footer.m_category = std::get<Category>(category);

    const auto flags{rkg::detail::ByteHandler::fromByte(at(0x0B))};
    footer.m_respawns = flags.readBool(0);
    footer.m_hasMiiNameReplaced = flags.readBool(1);
    footer.m_hasMiiDataReplaced = flags.readBool(2);
    footer.m_potentiallyCheatedGhost = flags.readBool(3);
    footer.m_potentialRapidfire = flags.readBool(4);
    footer.m_potentialSlowdown = flags.readBool(5);
    footer.m_wentOob = flags.readBool(6);
    footer.m_cannoned = flags.readBool(7);

    const auto shroomstrat{Shroomstrat::create(at(0x0D), at(0x0E), at(0x0F), data[0x10])};
    if (std::holds_alternative<Shroomstrat::Error>(shroomstrat)) {
        return std::get<Shroomstrat::Error>(shroomstrat);
    }
    footer.m_shroomstrat = std::get<Shroomstrat>(shroomstrat);

    const auto moreFlags{rkg::detail::ByteHandler::fromByte(at(0x10))};
    if (version >= 2) {
        footer.m_finalLapDubiousIntersection = moreFlags.readBool(0);
        footer.m_usbGameCubeEnabled = moreFlags.readBool(1);
    }
    if (version >= 3) {
        footer.m_myStuffUsed = moreFlags.readBool(2);
        footer.m_myStuffEnabled = moreFlags.readBool(3);
    }
    if (version >= 7) {
        footer.m_antiTasDeliberatelyDisabled = moreFlags.readBool(4);
    }

    footer.m_rtcTimePausedTicks =
            rkg::detail::readBigEndian<std::uint64_t>(fromEnd(0x18, 8).data());
    footer.m_rtcTimePaused = durationFromTicks(footer.m_rtcTimePausedTicks);
    footer.m_rtcRaceStartTicks = rkg::detail::readBigEndian<std::uint64_t>(fromEnd(0x20, 8).data());
    footer.m_rtcRaceStart = dateTimeFromTicks(footer.m_rtcRaceStartTicks);
    footer.m_rtcRaceEndTicks = rkg::detail::readBigEndian<std::uint64_t>(fromEnd(0x28, 8).data());
    footer.m_rtcRaceEnd = dateTimeFromTicks(footer.m_rtcRaceEndTicks);

    // Exact lap time calculation
    const std::size_t lapCount{data[0x10]};
    if (lapCount > kMaxLapCount) {
        return ErrorKind::LapSplitIndexError;
    }
    footer.m_lapCount = static_cast<std::uint8_t>(lapCount);

    std::vector<header::InGameTime> lapTimes;
    for (std::size_t i{}; i < lapCount; ++i) {
        lapTimes.push_back(header::InGameTime::fromBytes(data.subspan(0x11 + i * 3, 3)));
    }

    // The lap differences are stored in reverse order
    footer.m_lapTrueTimeDifferenceData.resize(lapCount);
    const std::size_t differencesOffset{0x28 + lapCount * 0x04};
    for (std::size_t i{}; i < lapCount; ++i) {
        footer.m_lapTrueTimeDifferenceData[lapCount - 1 - i] =
                copyBytes<4>(fromEnd(differencesOffset - i * 4, 4));
    }

    footer.m_exactLapTimesUnreliable =
            detail::lapTimesUnreliable(footer.m_lapTrueTimeDifferenceData);
    footer.m_exactLapTimes = detail::exactLapTimes(lapTimes, footer.m_lapTrueTimeDifferenceData,
            footer.m_exactLapTimesUnreliable);

    if (version >= 5) {
        footer.m_securityDataV5 = copyBytes<0x0C>(fromEnd(0x5C, 0x0C));
    }
    if (version >= 3) {
        footer.m_securityDataV3 = copyBytes<0x04>(fromEnd(0x60, 0x04));
        footer.m_discRegion = regionFromByte(at(0x61));
    }

    if (version >= 2) {
        const auto intersections{rkg::detail::ByteHandler::fromBytes(fromEnd(0x64, 2))};
        std::vector<bool> lapIntersections;
        for (std::size_t lap{}; lap < lapCount; ++lap) {
            lapIntersections.push_back(intersections.readBool(static_cast<unsigned int>(9 - lap)));
        }
        footer.m_lapSplitDubiousIntersections = std::move(lapIntersections);

        const auto coreVersion{CTGPVersion::coreFromBytes(fromEnd(0x68, 4))};
        if (std::holds_alternative<CTGPVersion::Error>(coreVersion)) {
            return ErrorKind::CoreVersionInvalid;
        }
        footer.m_coreVersion = std::get<CTGPVersion>(coreVersion);
        footer.m_possibleReleaseVersions = CTGPVersion::releaseVersionsFromBytes(fromEnd(0x68, 4));
    } else {
        // Infer CORE 1.03.0134, since the next batch of updates after the TT release was CORE
        // 1.03.0136
        footer.m_coreVersion = CTGPVersion{1, 3, 134, std::nullopt};
        // Footer version 2 was introduced between the 1.03.1044 and 1.03.1046 updates
        footer.m_possibleReleaseVersions = std::vector{CTGPVersion{1, 3, 1044, std::nullopt}};
    }

    // Exact finish time calculation
    const auto finishTime{header::InGameTime::fromBytes(data.subspan(0x04, 3))};
    footer.m_finishTrueTimeDifferenceData = copyBytes<4>(fromEnd(0x6C, 4));
    float finishTrueTimeDifference{
            rkg::detail::floatFromBigEndian(footer.m_finishTrueTimeDifferenceData.data())};
    footer.m_exactFinishTimeUnreliable = finishTrueTimeDifference < -1.0F;
    if (footer.m_exactFinishTimeUnreliable) {
        finishTrueTimeDifference = 0.0F;
    }
    footer.m_exactFinishTime = ExactInGameTime::fromPicoseconds(
            detail::wrappingAdd(detail::inGameTimePicoseconds(finishTime),
                    detail::trueTimePicoseconds(finishTrueTimeDifference)));

    footer.m_playerId = rkg::detail::readBigEndian<std::uint64_t>(fromEnd(0x74, 8).data());
    footer.m_trackSha1 = copyBytes<0x14>(fromEnd(0x88, 0x14));
    footer.m_securityData = copyBytes<0x48>(fromEnd(0xD0, 0x48));
    if (version >= 7) {
        footer.m_antiTasSecurityData = copyBytes<0x0A>(fromEnd(0xDA, 0x0A));
    }

    // Pause times
    const ByteSpan compressedInputData{data.subspan(0x88, end - footer.m_length - 0x88)};
    std::vector<std::uint8_t> inputData;
    if (compressedInputData.subspan(4, 4).equals(magic("Yaz1"))) {
        auto decompressed{input::yaz1Decompress(compressedInputData.subspan(4))};
        if (!decompressed) {
            return ErrorKind::DataLengthTooShort;
        }
        inputData = std::move(*decompressed);
    } else {
        inputData = compressedInputData.toVector();
    }

    const std::size_t faceInputCount{rkg::detail::readBigEndian<std::uint16_t>(inputData.data())};
    std::uint32_t elapsedFrames{1};
    for (std::size_t offset{8}; offset < 8 + faceInputCount * 2 && offset + 2 <= inputData.size();
            offset += 2) {
        if (containsCtgpPause(inputData[offset])) {
            // Skip the 240 frame countdown, and another 2 frames because CTGP logs pauses 2 frames
            // after they happen
            double pauseSeconds{
                    static_cast<double>(elapsedFrames > 242 ? elapsedFrames - 242 : 0) / 59.94};
            std::uint16_t minutes{};
            std::uint16_t seconds{};

            while (pauseSeconds >= 60.0) {
                ++minutes;
                pauseSeconds -= 60.0;
            }
            while (pauseSeconds >= 1.0) {
                ++seconds;
                pauseSeconds -= 1.0;
            }
            const auto milliseconds{rkg::detail::integerCast<std::uint16_t>(pauseSeconds * 1000.0)};

            const auto pauseTime{header::InGameTime::create(minutes, seconds, milliseconds)};
            if (std::holds_alternative<header::InGameTime::Error>(pauseTime)) {
                return std::get<header::InGameTime::Error>(pauseTime);
            }
            footer.m_pauseTimes.push_back(std::get<header::InGameTime>(pauseTime));
        }

        elapsedFrames += inputData[offset + 1];
    }

    return footer;
}

std::vector<std::uint8_t> CTGPFooter::rawData() const {
    const std::size_t footerSize{m_footerVersion >= 7 ? kVersion7Length : kMinimumLength};
    std::vector<std::uint8_t> data(footerSize, 0);
    const std::size_t end{footerSize};
    const std::size_t lapCount{m_lapCount};

    writeBytes(data, end - 0x04, magic("CKGD"));
    rkg::detail::writeBigEndian(data.data() + end - 0x08, static_cast<std::uint32_t>(footerSize));
    data[end - 0x09] = m_footerVersion;
    data[end - 0x0A] = m_categoryByte;
    data[end - 0x0C] = m_shortcutByte;

    data[end - 0x0B] = static_cast<std::uint8_t>((m_respawns ? 0x01 : 0) |
            (m_hasMiiNameReplaced ? 0x02 : 0) | (m_hasMiiDataReplaced ? 0x04 : 0) |
            (m_potentiallyCheatedGhost ? 0x08 : 0) | (m_potentialRapidfire ? 0x10 : 0) |
            (m_potentialSlowdown ? 0x20 : 0) | (m_wentOob ? 0x40 : 0) | (m_cannoned ? 0x80 : 0));

    const auto shroomBytes{m_shroomstrat.toRawBytes()};
    data[end - 0x0D] = shroomBytes[0];
    data[end - 0x0E] = shroomBytes[1];
    data[end - 0x0F] = shroomBytes[2];

    data[end - 0x10] =
            static_cast<std::uint8_t>((m_finalLapDubiousIntersection.value_or(false) ? 0x01 : 0) |
                    (m_usbGameCubeEnabled.value_or(false) ? 0x02 : 0) |
                    (m_myStuffUsed.value_or(false) ? 0x04 : 0) |
                    (m_myStuffEnabled.value_or(false) ? 0x08 : 0) |
                    (m_antiTasDeliberatelyDisabled.value_or(false) ? 0x10 : 0));

    rkg::detail::writeBigEndian(data.data() + end - 0x18, m_rtcTimePausedTicks);
    rkg::detail::writeBigEndian(data.data() + end - 0x20, m_rtcRaceStartTicks);
    rkg::detail::writeBigEndian(data.data() + end - 0x28, m_rtcRaceEndTicks);

    // The lap true time differences are stored in reverse order
    const std::size_t base{end - 0x28 - lapCount * 4};
    for (std::size_t i{}; i < m_lapTrueTimeDifferenceData.size(); ++i) {
        writeBytes(data, base + i * 4,
                m_lapTrueTimeDifferenceData[m_lapTrueTimeDifferenceData.size() - 1 - i]);
    }

    if (m_securityDataV5) {
        writeBytes(data, end - 0x5C, *m_securityDataV5);
    }
    if (m_securityDataV3) {
        writeBytes(data, end - 0x60, *m_securityDataV3);
    }
    if (m_discRegion) {
        data[end - 0x61] = toByte(*m_discRegion);
    }

    // Bit (9 - lap) of the big-endian word stores each lap's flag
    if (m_lapSplitDubiousIntersections) {
        std::uint16_t word{};
        for (std::size_t lap{}; lap < m_lapSplitDubiousIntersections->size() && lap < lapCount;
                ++lap) {
            if ((*m_lapSplitDubiousIntersections)[lap]) {
                word = static_cast<std::uint16_t>(word | (1U << (9 - lap)));
            }
        }
        rkg::detail::writeBigEndian(data.data() + end - 0x64, word);
    }

    if (m_footerVersion >= 2) {
        writeBytes(data, end - 0x68, m_coreVersion.toCoreBytes());
    }

    writeBytes(data, end - 0x6C, m_finishTrueTimeDifferenceData);
    rkg::detail::writeBigEndian(data.data() + end - 0x74, m_playerId);
    writeBytes(data, end - 0x88, m_trackSha1);
    writeBytes(data, end - 0xD0, m_securityData);
    if (m_antiTasSecurityData) {
        writeBytes(data, end - 0xDA, *m_antiTasSecurityData);
    }

    return data;
}

std::optional<std::vector<bool>> CTGPFooter::lapSplitDubiousIntersections() const {
    if (!m_lapSplitDubiousIntersections) {
        return std::nullopt;
    }
    const std::size_t count{
            std::min<std::size_t>(m_lapSplitDubiousIntersections->size(), m_lapCount)};
    return std::vector<bool>{m_lapSplitDubiousIntersections->begin(),
            m_lapSplitDubiousIntersections->begin() + static_cast<std::ptrdiff_t>(count)};
}

std::vector<ExactInGameTime> CTGPFooter::exactLapTimes() const {
    const std::size_t count{std::min<std::size_t>(m_exactLapTimes.size(), m_lapCount)};
    return {m_exactLapTimes.begin(), m_exactLapTimes.begin() + static_cast<std::ptrdiff_t>(count)};
}

std::variant<ExactInGameTime, CTGPFooter::Error> CTGPFooter::exactLapTime(
        const std::size_t index) const {
    if (index >= m_lapCount || index >= m_exactLapTimes.size()) {
        return ErrorKind::LapSplitIndexError;
    }
    return m_exactLapTimes[index];
}

} // namespace rkg::footer::ctgp
