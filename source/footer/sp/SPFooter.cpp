#include "../ExactLapTimes.hpp"
#include <algorithm>
#include <rkg/detail/Bits.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/footer/sp/SPFooter.hpp>

namespace rkg::footer::sp {

namespace {

constexpr std::size_t kMinimumLength{0x50};
constexpr std::size_t kMaxLapCount{11};
constexpr std::size_t kSha1Offset{0x04};
constexpr std::size_t kLapDifferencesOffset{0x18};
constexpr std::size_t kFlagsOffset{0x44};

} // namespace

std::variant<SPFooter, SPFooter::Error> SPFooter::createFromBytes(const ByteSpan ghostData) {
    if (ghostData.size() < 0x0C) {
        return ErrorKind::DataLengthTooShort;
    }
    if (!ghostData.first(4).equals(magic("RKGD"))) {
        return ErrorKind::NotRKGD;
    }
    if (!ghostData.subspan(ghostData.size() - 0x08, 4).equals(magic("SPGD"))) {
        return ErrorKind::NotSPGD;
    }

    const std::size_t footerLength{
            static_cast<std::size_t>(rkg::detail::readBigEndian<std::uint32_t>(
                    ghostData.data() + ghostData.size() - 0x0C)) +
            0x08};
    if (footerLength < kMinimumLength || ghostData.size() < 0x88 + footerLength + 0x04) {
        return ErrorKind::DataLengthTooShort;
    }

    SPFooter footer{};
    const ByteSpan data{ghostData.subspan(ghostData.size() - footerLength - 0x04, footerLength)};

    footer.m_footerVersion = rkg::detail::readBigEndian<std::uint32_t>(data.data());
    if (footer.m_footerVersion > 5) {
        return ErrorKind::InvalidFooterVersion;
    }
    footer.m_possibleSpVersions = SPVersion::fromFooterVersion(footer.m_footerVersion);

    std::copy_n(data.data() + kSha1Offset, footer.m_trackSha1.size(), footer.m_trackSha1.begin());

    // Exact lap time calculation
    const std::size_t lapCount{ghostData[0x10]};
    if (lapCount == 0 || lapCount > kMaxLapCount) {
        return ErrorKind::LapSplitIndexError;
    }
    footer.m_lapCount = static_cast<std::uint8_t>(lapCount);

    std::vector<header::InGameTime> lapTimes;
    for (std::size_t i{}; i < lapCount; ++i) {
        lapTimes.push_back(header::InGameTime::fromBytes(ghostData.subspan(0x11 + i * 3, 3)));
    }

    footer.m_lapTrueTimeDifferenceData.resize(lapCount);
    for (std::size_t i{}; i < lapCount; ++i) {
        std::copy_n(data.data() + kLapDifferencesOffset + i * 4, 4,
                footer.m_lapTrueTimeDifferenceData[i].begin());
    }

    footer.m_exactLapTimesUnreliable =
            detail::lapTimesUnreliable(footer.m_lapTrueTimeDifferenceData);
    footer.m_exactLapTimes = detail::exactLapTimes(lapTimes, footer.m_lapTrueTimeDifferenceData,
            footer.m_exactLapTimesUnreliable);

    ctgp::ExactInGameTime exactFinishTime{};
    for (const ctgp::ExactInGameTime &lapTime : footer.m_exactLapTimes) {
        exactFinishTime += lapTime;
    }

    const float finishTrueTimeDifference{
            rkg::detail::floatFromBigEndian(footer.m_lapTrueTimeDifferenceData.back().data())};
    if (footer.m_exactLapTimesUnreliable && finishTrueTimeDifference > -1.0F) {
        const auto totalPicoseconds{static_cast<std::int64_t>(exactFinishTime.totalPicoseconds())};
        exactFinishTime = ctgp::ExactInGameTime::fromPicoseconds(detail::wrappingAdd(
                totalPicoseconds, detail::trueTimePicoseconds(finishTrueTimeDifference)));
        footer.m_exactFinishTimeUnreliable = false;
    } else {
        footer.m_exactFinishTimeUnreliable = footer.m_exactLapTimesUnreliable;
    }
    footer.m_exactFinishTime = exactFinishTime;

    const auto flags{rkg::detail::ByteHandler::fromByte(data[kFlagsOffset])};
    footer.m_is200cc = flags.readBool(7);
    footer.m_hasUltraShortcut = flags.readBool(6);
    footer.m_hasHorizontalWallGlitch = flags.readBool(5);
    footer.m_hasWallride = flags.readBool(4);

    if (footer.m_footerVersion >= 1) {
        const std::uint32_t shroomData{
                rkg::detail::readBigEndian<std::uint32_t>(data.data() + kFlagsOffset) >> 8};
        const auto shroomstrat{
                Shroomstrat::create(static_cast<std::uint16_t>((shroomData >> 15) & 0x1F),
                        static_cast<std::uint16_t>((shroomData >> 10) & 0x1F),
                        static_cast<std::uint16_t>((shroomData >> 5) & 0x1F),
                        static_cast<std::uint16_t>(lapCount))};
        if (std::holds_alternative<Shroomstrat::Error>(shroomstrat)) {
            return std::get<Shroomstrat::Error>(shroomstrat);
        }
        footer.m_shroomstrat = std::get<Shroomstrat>(shroomstrat);
    }

    const auto moreFlags{rkg::detail::ByteHandler::fromByte(data[kFlagsOffset + 2])};
    if (footer.m_footerVersion >= 3) {
        footer.m_isVanillaModeEnabled = moreFlags.readBool(4);
    }
    if (footer.m_footerVersion >= 4) {
        footer.m_hasSimplifiedControls = moreFlags.readBool(3);
    }
    if (footer.m_footerVersion >= 5) {
        footer.m_setInMirror = moreFlags.readBool(2);
    }

    footer.m_length = static_cast<std::uint32_t>(footerLength);
    return footer;
}

std::vector<std::uint8_t> SPFooter::rawData() const {
    std::vector<std::uint8_t> data(4);
    rkg::detail::writeBigEndian(data.data(), m_footerVersion);
    data.insert(data.end(), m_trackSha1.begin(), m_trackSha1.end());
    for (const auto &lap : m_lapTrueTimeDifferenceData) {
        data.insert(data.end(), lap.begin(), lap.end());
    }
    data.resize(data.size() + (kMaxLapCount - m_lapCount) * 4, 0);

    const auto shrooms{m_shroomstrat ? m_shroomstrat->toRawBytes() : std::array<std::uint8_t, 3>{}};

    std::array<std::uint8_t, 4> flags{};
    rkg::detail::writeBits(flags.data(), 0, 0, 1, m_is200cc ? 1 : 0);
    rkg::detail::writeBits(flags.data(), 0, 1, 1, m_hasUltraShortcut ? 1 : 0);
    rkg::detail::writeBits(flags.data(), 0, 2, 1, m_hasHorizontalWallGlitch ? 1 : 0);
    rkg::detail::writeBits(flags.data(), 0, 3, 1, m_hasWallride ? 1 : 0);
    rkg::detail::writeBits(flags.data(), 0, 4, 5, shrooms[0]);
    rkg::detail::writeBits(flags.data(), 1, 1, 5, shrooms[1]);
    rkg::detail::writeBits(flags.data(), 1, 6, 5, shrooms[2]);
    rkg::detail::writeBits(flags.data(), 2, 3, 1, m_isVanillaModeEnabled.value_or(false) ? 1 : 0);
    rkg::detail::writeBits(flags.data(), 2, 4, 1, m_hasSimplifiedControls.value_or(false) ? 1 : 0);
    rkg::detail::writeBits(flags.data(), 2, 5, 1, m_setInMirror.value_or(false) ? 1 : 0);
    data.insert(data.end(), flags.begin(), flags.end());

    std::array<std::uint8_t, 4> length{};
    rkg::detail::writeBigEndian(length.data(), m_length - 8);
    data.insert(data.end(), length.begin(), length.end());

    const auto spgd{magic("SPGD")};
    data.insert(data.end(), spgd.begin(), spgd.end());
    return data;
}

std::vector<ctgp::ExactInGameTime> SPFooter::exactLapTimes() const {
    const std::size_t count{std::min<std::size_t>(m_exactLapTimes.size(), m_lapCount)};
    return {m_exactLapTimes.begin(), m_exactLapTimes.begin() + static_cast<std::ptrdiff_t>(count)};
}

std::variant<ctgp::ExactInGameTime, SPFooter::Error> SPFooter::exactLapTime(
        const std::size_t index) const {
    if (index >= m_lapCount || index >= m_exactLapTimes.size()) {
        return ErrorKind::LapSplitIndexError;
    }
    return m_exactLapTimes[index];
}

} // namespace rkg::footer::sp
