#include <rkg/Crc.hpp>
#include <rkg/detail/Bits.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/detail/File.hpp>
#include <rkg/header/Header.hpp>

namespace rkg::header {

namespace {

/// @brief Writes a packed InGameTime (7 minute bits + 7 second bits + 10 millisecond bits)
void writeInGameTime(std::uint8_t *buffer, const std::size_t byteOffset,
        const InGameTime &inGameTime) {
    std::size_t bitOffset{byteOffset * 8};

    detail::writeBits(buffer, bitOffset / 8, bitOffset % 8, 7, inGameTime.minutes());
    bitOffset += 7;
    detail::writeBits(buffer, bitOffset / 8, bitOffset % 8, 7, inGameTime.seconds());
    bitOffset += 7;
    detail::writeBits(buffer, bitOffset / 8, bitOffset % 8, 10, inGameTime.milliseconds());
}

/// @brief Finds the location stored in a header, trying the newest Extended Regions version first
location::Location findLocation(const std::uint8_t countryId, const std::uint8_t subregionId) {
    using location::Version;
    for (const Version version : {Version::ER12, Version::ER11, Version::ER10, Version::Vanilla}) {
        const auto location{location::Location::find(countryId, subregionId, version)};
        if (location) {
            return *location;
        }
    }
    return location::Location{};
}

} // namespace

Header::Header(const InGameTime finishTime, const SlotId slotId, const combo::Combo combo,
        const Date dateSet, const Controller controller, const GhostType ghostType,
        const DriftType driftType, const std::uint16_t lapCount,
        const std::array<InGameTime, kMaxLapCount> &lapSplitTimes,
        const location::Location location, mii::Mii mii)
    : m_finishTime{finishTime}, m_slotId{slotId}, m_combo{combo}, m_dateSet{dateSet},
      m_controller{controller}, m_ghostType{ghostType}, m_driftType{driftType},
      m_lapCount{lapCount}, m_lapSplitTimes{lapSplitTimes}, m_location{location},
      m_mii{std::move(mii)} {}

std::variant<Header, Header::Error> Header::createFromFile(const std::filesystem::path &path) {
    const auto data{detail::readFile(path, kSize)};
    if (!data || data->size() < kSize) {
        return ErrorKind::IOError;
    }
    return createFromBytes(*data);
}

std::variant<Header, Header::Error> Header::createFromBytes(const ByteSpan bytes) {
    if (bytes.size() != kSize) {
        return ErrorKind::NotCorrectSize;
    }
    if (!bytes.first(4).equals(magic("RKGD"))) {
        return ErrorKind::NotRKGD;
    }

    Header header{};
    header.m_finishTime = InGameTime::fromBytes(bytes.subspan(0x04, 3));

    const auto slotId{slotIdFromByte(static_cast<std::uint8_t>(bytes[0x07] >> 2))};
    if (std::holds_alternative<SlotIdError>(slotId)) {
        return std::get<SlotIdError>(slotId);
    }
    header.m_slotId = std::get<SlotId>(slotId);

    const auto combo{combo::Combo::fromBytes(bytes.subspan(0x08, 2))};
    if (std::holds_alternative<combo::Combo::Error>(combo)) {
        return std::get<combo::Combo::Error>(combo);
    }
    header.m_combo = std::get<combo::Combo>(combo);

    const auto dateSet{Date::fromBytes(bytes.subspan(0x09, 3))};
    if (std::holds_alternative<Date::Error>(dateSet)) {
        return std::get<Date::Error>(dateSet);
    }
    header.m_dateSet = std::get<Date>(dateSet);

    const auto controller{controllerFromByte(static_cast<std::uint8_t>(bytes[0x0B] & 0x0F))};
    if (std::holds_alternative<ControllerError>(controller)) {
        return std::get<ControllerError>(controller);
    }
    header.m_controller = std::get<Controller>(controller);

    header.m_compressed = detail::ByteHandler::fromByte(bytes[0x0C]).readBool(3);

    // if any bits surrounding the compressed flag are 1, data is malformed
    if ((bytes[0x0C] & 0xF6) != 0) {
        return ErrorKind::MalformedData;
    }

    auto ghostTypeBytes{detail::ByteHandler::fromBytes(bytes.subspan(0x0C, 2))};
    ghostTypeBytes.shiftRight(2);
    const auto ghostType{
            ghostTypeFromByte(static_cast<std::uint8_t>(ghostTypeBytes.copyByte(1) & 0x7F))};
    if (std::holds_alternative<GhostTypeError>(ghostType)) {
        return std::get<GhostTypeError>(ghostType);
    }
    header.m_ghostType = std::get<GhostType>(ghostType);

    header.m_driftType = detail::ByteHandler::fromByte(bytes[0x0D]).readBool(1) ?
            DriftType::Automatic :
            DriftType::Manual;

    // last bit of 0x0D is unused, if it's nonzero it's malformed
    if (detail::ByteHandler::fromByte(bytes[0x0D]).readBool(0)) {
        return ErrorKind::MalformedData;
    }

    header.m_decompressedInputDataLength =
            detail::readBigEndian<std::uint16_t>(bytes.data() + 0x0E);

    header.m_lapCount = bytes[0x10];
    for (std::size_t i{}; i < header.m_lapCount && i < kMaxLapCount; ++i) {
        header.m_lapSplitTimes[i] = InGameTime::fromBytes(bytes.subspan(0x11 + i * 3, 3));
    }

    header.m_location = findLocation(bytes[0x34], bytes[0x35]);

    // 0x38-0x3B is unused, if it's nonzero it's malformed
    if (detail::readBigEndian<std::uint32_t>(bytes.data() + 0x38)) {
        return ErrorKind::MalformedData;
    }

    auto mii{mii::Mii::createFromBytes(bytes.subspan(0x3C, mii::Mii::kSize))};
    if (std::holds_alternative<mii::Mii::Error>(mii)) {
        return std::get<mii::Mii::Error>(mii);
    }
    header.m_mii = std::move(std::get<mii::Mii>(mii));

    return header;
}

std::array<std::uint8_t, Header::kSize> Header::rawData() const {
    return rawData(m_compressed, m_decompressedInputDataLength);
}

std::array<std::uint8_t, Header::kSize> Header::rawData(const bool compressed,
        const std::uint16_t decompressedInputDataLength) const {
    std::array<std::uint8_t, kSize> data{};
    std::uint8_t *const buffer{data.data()};

    const auto rkgd{magic("RKGD")};
    for (std::size_t i{}; i < rkgd.size(); ++i) {
        data[i] = rkgd[i];
    }
    writeInGameTime(buffer, 0x04, m_finishTime);
    detail::writeBits(buffer, 0x07, 0, 6, toByte(m_slotId));
    detail::writeBits(buffer, 0x08, 0, 6, toByte(m_combo.vehicle()));
    detail::writeBits(buffer, 0x08, 6, 6, toByte(m_combo.character()));
    detail::writeBits(buffer, 0x09, 4, 7,
            static_cast<std::uint64_t>(m_dateSet.year() - Date::kMinYear));
    detail::writeBits(buffer, 0x0A, 3, 4, m_dateSet.month());
    detail::writeBits(buffer, 0x0A, 7, 5, m_dateSet.day());
    detail::writeBits(buffer, 0x0B, 4, 4, toByte(m_controller));
    detail::writeBits(buffer, 0x0C, 4, 1, compressed ? 1 : 0);
    detail::writeBits(buffer, 0x0C, 7, 7, toByte(m_ghostType));
    detail::writeBits(buffer, 0x0D, 6, 1, isAutomaticDrift() ? 1 : 0);
    detail::writeBigEndian(buffer + 0x0E, decompressedInputDataLength);
    data[0x10] = static_cast<std::uint8_t>(m_lapCount);
    for (std::size_t i{}; i < kMaxLapCount; ++i) {
        writeInGameTime(buffer, 0x11 + i * 3, m_lapSplitTimes[i]);
    }

    const bool countrySet{m_location.country() != location::Country::NotSet};
    data[0x34] = toByte(m_location.country());
    data[0x35] = countrySet ? m_location.subregion().toByte() : 0xFF;
    if (!countrySet) {
        // The location code is 0xFFFF when no country is set
        data[0x36] = 0xFF;
        data[0x37] = 0xFF;
    }

    const auto miiData{m_mii.rawData()};
    for (std::size_t i{}; i < miiData.size(); ++i) {
        data[0x3C + i] = miiData[i];
    }
    detail::writeBigEndian(buffer + 0x86, crc16(miiData));

    return data;
}

std::vector<InGameTime> Header::lapSplitTimes() const {
    const std::size_t lapCount{m_lapCount < kMaxLapCount ? m_lapCount : kMaxLapCount};
    return {m_lapSplitTimes.begin(),
            m_lapSplitTimes.begin() + static_cast<std::ptrdiff_t>(lapCount)};
}

std::variant<InGameTime, Header::Error> Header::lapSplitTime(const std::size_t index) const {
    if (index >= m_lapCount || index >= kMaxLapCount) {
        return ErrorKind::LapSplitIndexError;
    }
    return m_lapSplitTimes[index];
}

void Header::setLapSplitTime(const std::size_t index, const InGameTime lapSplitTime) {
    if (index >= m_lapCount || index >= kMaxLapCount) {
        return;
    }
    m_lapSplitTimes[index] = lapSplitTime;
}

std::uint16_t Header::miiCrc16() const {
    return crc16(m_mii.rawData());
}

} // namespace rkg::header
