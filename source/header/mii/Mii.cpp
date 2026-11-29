#include <rkg/detail/Bits.hpp>
#include <rkg/detail/ByteHandler.hpp>
#include <rkg/detail/File.hpp>
#include <rkg/detail/Utf16.hpp>
#include <rkg/header/mii/Mii.hpp>

namespace rkg::header::mii {

namespace {

/// @brief 2006-01-01 00:00:00, the epoch of Mii creation timestamps
constexpr std::int64_t kMiiEpoch{1'136'073'600};
constexpr std::size_t kNameSize{0x14};

/// @brief Converts a 29-bit Mii creation timestamp, which counts in 4 second ticks, into a date
DateTime creationDateFromTimestamp(const std::uint32_t timestamp) {
    return DateTime::fromUnixTimestamp(kMiiEpoch + static_cast<std::int64_t>(timestamp) * 4);
}

/// @brief Converts a date into a Mii creation timestamp (not masked to 29 bits)
std::uint32_t timestampFromCreationDate(const DateTime &date) {
    const std::int64_t totalSeconds{date.secondsSince(DateTime::fromUnixTimestamp(kMiiEpoch))};
    return detail::integerCast<std::uint32_t>(std::floor(static_cast<double>(totalSeconds) * 0.25));
}

std::uint32_t miiIdPrefix(const MiiType miiType) {
    return static_cast<std::uint32_t>(toByte(miiType)) << 29;
}

void appendName(std::vector<std::uint8_t> &data, const std::string &name) {
    std::array<std::uint8_t, kNameSize> nameBytes{};
    const auto utf16{detail::utf8ToUtf16(name)};
    if (utf16) {
        const auto bytes{detail::utf16ToBigEndianBytes(*utf16)};
        for (std::size_t i{}; i < bytes.size() && i < nameBytes.size(); ++i) {
            nameBytes[i] = bytes[i];
        }
    }
    data.insert(data.end(), nameBytes.begin(), nameBytes.end());
}

template <std::size_t N>
void append(std::vector<std::uint8_t> &data, const std::array<std::uint8_t, N> &bytes) {
    data.insert(data.end(), bytes.begin(), bytes.end());
}

void appendBigEndian(std::vector<std::uint8_t> &data, const std::uint32_t value) {
    std::array<std::uint8_t, 4> bytes{};
    detail::writeBigEndian(bytes.data(), value);
    append(data, bytes);
}

std::optional<std::size_t> utf16Length(const std::string_view string) {
    const auto utf16{detail::utf8ToUtf16(string)};
    if (!utf16) {
        return std::nullopt;
    }
    return utf16->size();
}

template <typename T>
bool isError(const T &result) {
    return std::holds_alternative<typename std::variant_alternative_t<1, T>>(result);
}

} // namespace

Mii::Mii()
    : Mii{false, Birthday{}, FavoriteColor::Red, false, "no name",
              std::get<Build>(Build::create(64, 64)), MiiType::Normal,
              std::get<DateTime>(DateTime::create(2006, 1, 1, 0, 0, 8)), 3'976'168'146,
              Head{HeadShape::Sharp, SkinTone::Natural, FaceFeatures::None}, false, false,
              Hair{HairType::NormalLong, HairColor::Chocolate, false},
              std::get<Eyebrows>(Eyebrows::create(6, 4, 2, 10, HairColor::Chocolate,
                      EyebrowType::FlatAngledLarge)),
              std::get<Eyes>(Eyes::create(4, 4, 2, 12, EyeColor::Black, EyeType::Normal)),
              std::get<Nose>(Nose::create(9, 4, NoseType::Normal)),
              std::get<Lips>(Lips::create(13, 4, LipsType::Neutral, LipsColor::Orange)),
              std::get<Glasses>(Glasses::create(10, 4, GlassesType::None, GlassesColor::Black)),
              std::get<FacialHair>(FacialHair::create(BeardType::None, MustacheType::None,
                      HairColor::Black, 4, 10)),
              std::get<Mole>(Mole::create(false, 2, 20, 4)), ""} {}

Mii::Mii(const bool isGirl, const Birthday birthday, const FavoriteColor favoriteColor,
        const bool isFavorite, std::string name, const Build build, const MiiType miiType,
        const DateTime creationDate, const std::uint32_t systemId, const Head head,
        const bool mingleEnabled, const bool downloaded, const Hair hair, const Eyebrows eyebrows,
        const Eyes eyes, const Nose nose, const Lips lips, const Glasses glasses,
        const FacialHair facialHair, const Mole mole, std::string creatorName)
    : m_isGirl{isGirl}, m_birthday{birthday}, m_favoriteColor{favoriteColor},
      m_isFavorite{isFavorite}, m_name{std::move(name)}, m_build{build}, m_miiType{miiType},
      m_creationDate{creationDate},
      m_miiId{miiIdPrefix(miiType) | (timestampFromCreationDate(creationDate) & 0x1FFFFFFF)},
      m_systemId{systemId}, m_head{head}, m_mingleOff{!mingleEnabled}, m_downloaded{downloaded},
      m_hair{hair}, m_eyebrows{eyebrows}, m_eyes{eyes}, m_nose{nose}, m_lips{lips},
      m_glasses{glasses}, m_facialHair{facialHair}, m_mole{mole},
      m_creatorName{std::move(creatorName)} {}

std::variant<Mii, Mii::Error> Mii::createFromBytes(const ByteSpan bytes) {
    if (bytes.size() != kSize) {
        return ErrorKind::InvalidLength;
    }

    Mii mii{};

    const auto infoBytes{detail::ByteHandler::fromBytes(bytes.first(2))};
    mii.m_isGirl = infoBytes.readBool(6);
    const auto birthday{Birthday::fromBytes(bytes.first(2))};
    if (isError(birthday)) {
        return std::get<Birthday::Error>(birthday);
    }
    mii.m_birthday = std::get<Birthday>(birthday);

    const auto favoriteColor{
            favoriteColorFromByte(static_cast<std::uint8_t>((bytes[0x01] >> 1) & 0x0F))};
    if (!favoriteColor) {
        return ErrorKind::FavoriteColorInvalid;
    }
    mii.m_favoriteColor = *favoriteColor;
    mii.m_isFavorite = (bytes[0x01] & 0x01) != 0;

    const auto name{detail::utf16BeToUtf8(bytes.subspan(0x02, kNameSize))};
    if (!name) {
        return ErrorKind::NameInvalid;
    }
    mii.m_name = *name;

    const auto build{Build::fromBytes(bytes.subspan(0x16, 2))};
    if (isError(build)) {
        return std::get<Build::Error>(build);
    }
    mii.m_build = std::get<Build>(build);

    const auto miiType{miiTypeFromByte(static_cast<std::uint8_t>(bytes[0x18] >> 5))};
    if (!miiType) {
        return ErrorKind::MiiTypeInvalid;
    }
    mii.m_miiType = *miiType;

    mii.m_miiId = detail::readBigEndian<std::uint32_t>(bytes.data() + 0x18);
    mii.m_creationDate = creationDateFromTimestamp(mii.m_miiId & 0x1FFFFFFF);
    mii.m_systemId = detail::readBigEndian<std::uint32_t>(bytes.data() + 0x1C);

    const auto headBytes{detail::ByteHandler::fromBytes(bytes.subspan(0x20, 2))};
    mii.m_mingleOff = headBytes.readBool(10);
    mii.m_downloaded = headBytes.readBool(8);
    const auto head{Head::fromBytes(bytes.subspan(0x20, 2))};
    if (isError(head)) {
        return std::get<Head::Error>(head);
    }
    mii.m_head = std::get<Head>(head);

    const auto hair{Hair::fromBytes(bytes.subspan(0x22, 2))};
    if (isError(hair)) {
        return std::get<Hair::Error>(hair);
    }
    mii.m_hair = std::get<Hair>(hair);

    const auto eyebrows{Eyebrows::fromBytes(bytes.subspan(0x24, 4))};
    if (isError(eyebrows)) {
        return std::get<Eyebrows::Error>(eyebrows);
    }
    mii.m_eyebrows = std::get<Eyebrows>(eyebrows);

    const auto eyes{Eyes::fromBytes(bytes.subspan(0x28, 4))};
    if (isError(eyes)) {
        return std::get<Eyes::Error>(eyes);
    }
    mii.m_eyes = std::get<Eyes>(eyes);

    const auto nose{Nose::fromBytes(bytes.subspan(0x2C, 2))};
    if (isError(nose)) {
        return std::get<Nose::Error>(nose);
    }
    mii.m_nose = std::get<Nose>(nose);

    const auto lips{Lips::fromBytes(bytes.subspan(0x2E, 2))};
    if (isError(lips)) {
        return std::get<Lips::Error>(lips);
    }
    mii.m_lips = std::get<Lips>(lips);

    const auto glasses{Glasses::fromBytes(bytes.subspan(0x30, 2))};
    if (isError(glasses)) {
        return std::get<Glasses::Error>(glasses);
    }
    mii.m_glasses = std::get<Glasses>(glasses);

    const auto facialHair{FacialHair::fromBytes(bytes.subspan(0x32, 2))};
    if (isError(facialHair)) {
        return std::get<FacialHair::Error>(facialHair);
    }
    mii.m_facialHair = std::get<FacialHair>(facialHair);

    const auto mole{Mole::fromBytes(bytes.subspan(0x34, 2))};
    if (isError(mole)) {
        return std::get<Mole::Error>(mole);
    }
    mii.m_mole = std::get<Mole>(mole);

    const auto creatorName{detail::utf16BeToUtf8(bytes.subspan(0x36, kNameSize))};
    if (!creatorName) {
        return ErrorKind::NameInvalid;
    }
    mii.m_creatorName = *creatorName;

    const auto clean{mii.fieldBytes()};
    for (std::size_t i{}; i < kSize; ++i) {
        mii.m_reserved[i] = static_cast<std::uint8_t>(bytes[i] ^ clean[i]);
    }

    return mii;
}

std::variant<Mii, Mii::Error> Mii::createFromFile(const std::filesystem::path &path) {
    const auto data{detail::readFile(path)};
    if (!data) {
        return ErrorKind::IOError;
    }

    ByteSpan bytes{*data};
    if (bytes.size() >= 0x3C && bytes.first(4).equals(magic("RKGD"))) {
        // Mii data starts at offset 0x3C in an RKG file
        bytes = bytes.subspan(0x3C);
    }

    if (bytes.size() < kSize) {
        return ErrorKind::InvalidLength;
    }

    return createFromBytes(bytes.first(kSize));
}

std::variant<std::monostate, Mii::Error> Mii::saveToFile(const std::filesystem::path &path) const {
    if (!detail::writeFile(path, rawData())) {
        return ErrorKind::IOError;
    }
    return {};
}

std::array<std::uint8_t, Mii::kSize> Mii::rawData() const {
    auto data{fieldBytes()};
    for (std::size_t i{}; i < kSize; ++i) {
        data[i] |= m_reserved[i];
    }
    return data;
}

std::array<std::uint8_t, Mii::kSize> Mii::fieldBytes() const {
    std::vector<std::uint8_t> data;
    data.reserve(kSize);

    auto infoBytes{m_birthday.toBytes()};
    infoBytes[0] = static_cast<std::uint8_t>(infoBytes[0] | ((m_isGirl ? 1 : 0) << 6));
    infoBytes[1] = static_cast<std::uint8_t>(infoBytes[1] | (toByte(m_favoriteColor) << 1));
    infoBytes[1] = static_cast<std::uint8_t>(infoBytes[1] | (m_isFavorite ? 1 : 0));
    append(data, infoBytes);

    appendName(data, m_name);
    append(data, m_build.toBytes());
    appendBigEndian(data, m_miiId);
    appendBigEndian(data, m_systemId);

    auto headBytes{m_head.toBytes()};
    headBytes[1] = static_cast<std::uint8_t>(headBytes[1] | ((m_mingleOff ? 1 : 0) << 2));
    headBytes[1] = static_cast<std::uint8_t>(headBytes[1] | (m_downloaded ? 1 : 0));
    append(data, headBytes);

    append(data, m_hair.toBytes());
    append(data, m_eyebrows.toBytes());
    append(data, m_eyes.toBytes());
    append(data, m_nose.toBytes());
    append(data, m_lips.toBytes());
    append(data, m_glasses.toBytes());
    append(data, m_facialHair.toBytes());
    append(data, m_mole.toBytes());
    appendName(data, m_creatorName);

    std::array<std::uint8_t, kSize> result{};
    for (std::size_t i{}; i < kSize; ++i) {
        result[i] = data[i];
    }
    return result;
}

void Mii::setBirthday(const Birthday birthday) {
    m_birthday = birthday;
    m_reserved[0x00] = static_cast<std::uint8_t>(m_reserved[0x00] & 0xC0);
    m_reserved[0x01] = static_cast<std::uint8_t>(m_reserved[0x01] & 0x1F);
}

void Mii::setName(const std::string_view name) {
    const auto length{utf16Length(name)};
    if (!length || *length > kMaxNameLength) {
        return;
    }
    m_name = name;
    for (std::size_t i{0x02}; i < 0x16; ++i) {
        m_reserved[i] = 0;
    }
}

void Mii::setMiiType(const MiiType miiType) {
    if (m_miiType == miiType) {
        return;
    }
    m_miiId = (m_miiId & 0x1FFFFFFF) | miiIdPrefix(miiType);
    m_miiType = miiType;
}

void Mii::setCreationDate(const DateTime &creationDate) {
    m_miiId = (m_miiId & 0xE0000000) | (timestampFromCreationDate(creationDate) & 0x1FFFFFFF);
    m_creationDate = creationDate;
}

void Mii::setCreatorName(const std::string_view creatorName) {
    const auto length{utf16Length(creatorName)};
    if (!length || *length > kMaxNameLength) {
        return;
    }
    m_creatorName = creatorName;
    for (std::size_t i{0x36}; i < kSize; ++i) {
        m_reserved[i] = 0;
    }
}

bool Mii::operator==(const Mii &other) const {
    return m_isGirl == other.m_isGirl && m_birthday == other.m_birthday &&
            m_favoriteColor == other.m_favoriteColor && m_isFavorite == other.m_isFavorite &&
            m_name == other.m_name && m_build == other.m_build && m_miiType == other.m_miiType &&
            m_creationDate == other.m_creationDate && m_miiId == other.m_miiId &&
            m_systemId == other.m_systemId && m_head == other.m_head &&
            m_mingleOff == other.m_mingleOff && m_downloaded == other.m_downloaded &&
            m_hair == other.m_hair && m_eyebrows == other.m_eyebrows && m_eyes == other.m_eyes &&
            m_nose == other.m_nose && m_lips == other.m_lips && m_glasses == other.m_glasses &&
            m_facialHair == other.m_facialHair && m_mole == other.m_mole &&
            m_creatorName == other.m_creatorName;
}

} // namespace rkg::header::mii
