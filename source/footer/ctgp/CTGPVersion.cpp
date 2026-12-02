#include <rkg/footer/ctgp/CTGPVersion.hpp>
#include <string>

namespace rkg::footer::ctgp {

namespace {

struct ReleaseVersions {
    std::array<std::uint8_t, 4> coreVersion;
    std::vector<CTGPVersion> releaseVersions;
};

/// @brief CTGP release versions for each known CORE version.
const std::vector<ReleaseVersions> &releaseVersionTable() {
    static const std::vector<ReleaseVersions> kTable{
            {{0x01, 0x03, 0x01, 0x42}, {{1, 3, 1044, std::nullopt}}},
            {{0x01, 0x03, 0x01, 0x44}, {{1, 3, 1046, 5}}},
            {{0x01, 0x03, 0x01, 0x46}, {{1, 3, 1046, 5}}},
            {{0x01, 0x03, 0x01, 0x48}, {{1, 3, 1046, 5}}},
            {{0x01, 0x03, 0x01, 0x50}, {{1, 3, 1048, 5}, {1, 3, 1050, 4}, {1, 3, 1054, 5}}},
            {{0x01, 0x03, 0x01, 0x78}, {{1, 3, 1058, 6}}},
            {{0x01, 0x03, 0x01, 0x80}, {{1, 3, 1060, 6}}},
            {{0x01, 0x03, 0x01, 0x82}, {{1, 3, 1062, 4}, {1, 3, 1062, 5}}},
            {{0x01, 0x03, 0x01, 0x92}, {{1, 3, 1064, 6}}},
            {{0x01, 0x03, 0x02, 0x00},
                    {{1, 3, 1066, 5}, {1, 3, 1066, 6}, {1, 3, 1066, 7}, {1, 3, 1066, 8}}},
            {{0x01, 0x03, 0x02, 0x02}, {{1, 3, 1066, 9}}},
            {{0x01, 0x03, 0x02, 0x16},
                    {{1, 3, 1066, 10}, {1, 3, 1066, 11}, {1, 3, 1066, 12}, {1, 3, 1066, 13},
                            {1, 3, 1066, 14}, {1, 3, 1066, 15}}},
            {{0x01, 0x03, 0x02, 0x18}, {{1, 3, 1068, 5}, {1, 3, 1070, 2}}},
            {{0x01, 0x03, 0x02, 0x26}, {{1, 3, 1070, 2}}},
            {{0x01, 0x03, 0x02, 0x28}, {{1, 3, 1074, 6}}},
            {{0x01, 0x03, 0x02, 0x40}, {{1, 3, 1074, 9}}},
            {{0x01, 0x03, 0x02, 0x42}, {{1, 3, 1074, 10}}},
            {{0x01, 0x03, 0x02, 0x44}, {{1, 3, 1074, 11}}},
            {{0x01, 0x03, 0x02, 0x52}, {{1, 3, 1076, 6}}},
            {{0x01, 0x03, 0x02, 0x56}, {{1, 3, 1076, 9}}},
            {{0x01, 0x03, 0x02, 0x78}, {{1, 3, 1076, 12}, {1, 3, 1076, 15}}},
            {{0x01, 0x03, 0x02, 0x84}, {{1, 3, 1080, 8}, {1, 3, 1080, 9}, {1, 3, 1082, 3}}},
            {{0x01, 0x03, 0x02, 0x86},
                    {{1, 3, 1084, 3}, {1, 3, 1084, 5}, {1, 3, 1086, 4}, {1, 3, 1088, 3},
                            {1, 3, 1090, 4}, {1, 3, 1092, 2}}},
            {{0x01, 0x03, 0x02, 0x92}, {{1, 3, 1094, 4}}},
            {{0x01, 0x03, 0x02, 0x96}, {{1, 3, 1094, 8}}},
            {{0x01, 0x03, 0x03, 0x00}, {{1, 3, 1094, 12}, {1, 3, 1096, 4}, {1, 3, 1098, 3}}},
            {{0x01, 0x03, 0x03, 0x12},
                    {{1, 3, 1100, 5}, {1, 3, 1100, 8}, {1, 3, 1100, 10}, {1, 3, 1102, 4},
                            {1, 3, 1104, 4}, {1, 3, 1106, 3}}},
            {{0x01, 0x03, 0x03, 0x14}, {{1, 3, 1106, 6}, {1, 3, 1108, 4}, {1, 3, 1112, 4}}},
            {{0x01, 0x03, 0x03, 0x38}, {{1, 3, 1112, 8}, {1, 3, 1112, 10}, {1, 3, 1112, 12}}},
            {{0x01, 0x03, 0x03, 0x42},
                    {{1, 3, 1114, 4}, {1, 3, 1116, 2}, {1, 3, 1118, 4}, {1, 3, 1120, 5}}},
            {{0x01, 0x03, 0x03, 0x44}, {{1, 3, 1120, 7}}},
            {{0x01, 0x03, 0x03, 0x46},
                    {{1, 3, 1120, 10}, {1, 3, 1122, 4}, {1, 3, 1124, 4}, {1, 3, 1126, 4},
                            {1, 3, 1128, 3}}},
            {{0x01, 0x03, 0x03, 0x72}, {{1, 3, 1130, 6}}},
            {{0x01, 0x03, 0x03, 0x74},
                    {{1, 3, 1130, 8}, {1, 3, 1132, 4}, {1, 3, 1134, 2}, {1, 3, 1136, 4}}},
            {{0x01, 0x03, 0x03, 0x78},
                    {{1, 3, 1138, 4}, {1, 3, 1138, 7}, {1, 3, 1140, 4}, {1, 3, 1142, 4},
                            {1, 3, 1144, 4}}},
            {{0x01, 0x03, 0x03, 0x90}, {{1, 3, 1150, 9}}},
            {{0x01, 0x03, 0x03, 0x92}, {{1, 3, 1150, 11}, {1, 3, 1154, 5}}},
            {{0x01, 0x03, 0x03, 0x94}, {{1, 3, 1156, 6}}},
            {{0x01, 0x03, 0x03, 0x96}, {{1, 3, 1156, 9}, {1, 3, 1158, 3}}},
            {{0x01, 0x03, 0x03, 0x98}, {{1, 3, 1158, 5}}},
            {{0x01, 0x03, 0x04, 0x00},
                    {{1, 3, 1158, 7}, {1, 3, 1160, 5}, {1, 3, 1162, 3}, {1, 3, 1166, 5},
                            {1, 3, 1170, 5}}},
            {{0x01, 0x03, 0x04, 0x02}, {{1, 3, 1172, 5}}},
            {{0x01, 0x03, 0x04, 0x04}, {{1, 3, 1172, 7}}},
            {{0x01, 0x03, 0x04, 0x06}, {{1, 3, 1176, 6}, {1, 3, 1178, 3}}},
            {{0x01, 0x03, 0x04, 0x08}, {{1, 3, 1178, 5}}},
            {{0x01, 0x03, 0x04, 0x10},
                    {{1, 3, 1178, 10}, {1, 3, 1180, 5}, {1, 3, 1180, 7}, {1, 3, 1182, 4},
                            {1, 3, 1186, 5}, {1, 3, 1188, 3}, {1, 3, 1190, 5}, {1, 3, 1192, 3}}},
            {{0x01, 0x03, 0x04, 0x12}, {{1, 3, 1192, 5}, {1, 3, 1194, 4}, {1, 3, 1196, 2}}},
    };
    return kTable;
}

/// @brief Parses a binary-coded decimal digit, or returns std::nullopt for 0xA-0xF.
std::optional<std::uint16_t> decimalDigit(const std::uint8_t nibble) {
    if (nibble > 9) {
        return std::nullopt;
    }
    return nibble;
}

/// @brief Parses a byte's two hex digits as a two-digit decimal number.
std::optional<std::uint16_t> decimalFromBcd(const std::uint8_t byte) {
    const auto high{decimalDigit(static_cast<std::uint8_t>(byte >> 4))};
    const auto low{decimalDigit(static_cast<std::uint8_t>(byte & 0x0F))};
    if (!high || !low) {
        return std::nullopt;
    }
    return static_cast<std::uint16_t>(*high * 10 + *low);
}

/// @brief Parses a string of decimal digits as hexadecimal, returning 0 if the result doesn't fit
/// in a byte.
std::uint8_t byteFromDecimalDigits(const std::string &digits) {
    unsigned long value{};
    for (const char digit : digits) {
        value = value * 16 + static_cast<unsigned long>(digit - '0');
        if (value > 0xFF) {
            return 0;
        }
    }
    return static_cast<std::uint8_t>(value);
}

std::string zeroPadded(const std::uint16_t value, const std::size_t width) {
    std::string digits{std::to_string(value)};
    if (digits.size() < width) {
        digits.insert(0, width - digits.size(), '0');
    }
    return digits;
}

} // namespace

std::optional<std::vector<CTGPVersion>> CTGPVersion::releaseVersionsFromBytes(
        const ByteSpan bytes) {
    for (const auto &[coreVersion, releaseVersions] : releaseVersionTable()) {
        if (bytes.equals(coreVersion)) {
            return releaseVersions;
        }
    }
    return std::nullopt;
}

std::variant<CTGPVersion, CTGPVersion::Error> CTGPVersion::coreFromBytes(const ByteSpan bytes) {
    if (bytes.size() < 4) {
        return Error::CoreVersionInvalid;
    }
    const auto major{decimalFromBcd(bytes[0])};
    const auto minor{decimalFromBcd(bytes[1])};
    const auto revisionHigh{decimalFromBcd(bytes[2])};
    const auto revisionLow{decimalFromBcd(bytes[3])};
    if (!major || !minor || !revisionHigh || !revisionLow) {
        return Error::CoreVersionInvalid;
    }
    return CTGPVersion{*major, *minor,
            static_cast<std::uint16_t>(*revisionHigh * 100 + *revisionLow), std::nullopt};
}

std::array<std::uint8_t, 4> CTGPVersion::toCoreBytes() const {
    const std::string revision{zeroPadded(m_revision, 4)};
    return {byteFromDecimalDigits(zeroPadded(m_major, 2)),
            byteFromDecimalDigits(zeroPadded(m_minor, 2)),
            byteFromDecimalDigits(revision.substr(0, 2)),
            byteFromDecimalDigits(revision.substr(2, 2))};
}

std::ostream &operator<<(std::ostream &out, const CTGPVersion &version) {
    out << version.majorVersion() << '.' << zeroPadded(version.minorVersion(), 2) << '.'
        << zeroPadded(version.revision(), 4);
    if (version.subrevision()) {
        out << '-' << *version.subrevision();
    }
    return out;
}

} // namespace rkg::footer::ctgp
