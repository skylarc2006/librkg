#include "test_mii.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <rkg/header/mii/Mii.hpp>
#include <variant>
#include <vector>

using namespace rkg::header::mii;
using rkg::ByteSpan;
using rkg::DateTime;

namespace {

// 2006-01-01 00:00:00, the epoch of Mii creation timestamps
constexpr std::int64_t kMiiEpoch{1'136'073'600};

// A Mii encoded by hand from the layout at http://wiibrew.org/wiki/Mii_Data, with every field set
// to a non-default value and some unknown/padding bits set so they can be checked for preservation
constexpr std::array<std::uint8_t, Mii::kSize> kCustomMiiBytes{
        // invalid bit (padding), girl, March 14, Purple, favorite
        0xCD, 0xD1,
        // name "Luigi", null terminator, then leftover bytes (padding)
        0x00, 0x4C, 0x00, 0x75, 0x00, 0x69, 0x00, 0x67, 0x00, 0x69, 0x00, 0x00, 0xAB, 0xCD, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00,
        // height 100, weight 20
        0x64, 0x14,
        // Mii ID: Foreign type bits, timestamp 0x0123ABCD
        0xC1, 0x23, 0xAB, 0xCD,
        // system ID
        0x89, 0xAB, 0xCD, 0xEF,
        // Angular, Honey, Freckles, unknown bits 0b101, mingle on, unknown bit set, downloaded
        0xD0, 0xEB,
        // Afro, Blond, flipped, unknown bits 0b10001
        0x6D, 0xF1,
        // eyebrows: Hairy, unknown bit set, rotation 11, Gray, size 8, y 3, x 12
        0x96, 0xC0, 0x90, 0x3C,
        // eyes: CrowsFeet, rotation 7, y 18, Green, unknown bit set, size 7, x 12, unknown 0b00101
        0xBC, 0xF2, 0xBF, 0x85,
        // nose: Aquiline, size 8, y 18, unknown bits 0b011
        0xB8, 0x93,
        // lips: WaveAngry, Pink, size 8, y 18
        0x65, 0x12,
        // glasses: SemiOpaqueCatEye, Gray, unknown bit set, size 7, y 20
        0x8B, 0xF4,
        // facial hair: Horseshoe mustache, LionsManeLong beard, Walnut, size 8, y 16
        0xF7, 0x10,
        // mole: on, size 8, y 30, x 16, unknown bit set
        0xC7, 0xA1,
        // creator name "マリオ"
        0x30, 0xDE, 0x30, 0xEA, 0x30, 0xAA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00};

constexpr std::array<std::uint8_t, Mii::kSize> kDefaultMiiBytes{
        // boy, no birthday, Red, not favorite
        0x00, 0x00,
        // name "no name"
        0x00, 0x6E, 0x00, 0x6F, 0x00, 0x20, 0x00, 0x6E, 0x00, 0x61, 0x00, 0x6D, 0x00, 0x65, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00,
        // height 64, weight 64
        0x40, 0x40,
        // Mii ID: Normal type bits, timestamp 2 (2006-01-01 00:00:08)
        0x80, 0x00, 0x00, 0x02,
        // system ID
        0xEC, 0xFF, 0x82, 0xD2,
        // Sharp, Natural, no features, mingle off
        0x04, 0x04,
        // NormalLong, Chocolate, not flipped
        0x42, 0x40,
        // eyebrows: FlatAngledLarge, rotation 6, Chocolate, size 4, y 10, x 2
        0x31, 0x80, 0x28, 0xA2,
        // eyes: Normal, rotation 4, y 12, Black, size 4, x 2
        0x08, 0x8C, 0x08, 0x40,
        // nose: Normal, size 4, y 9
        0x14, 0x48,
        // lips: Neutral, Orange, size 4, y 13
        0xB8, 0x8D,
        // glasses: None, Black, size 4, y 10
        0x00, 0x8A,
        // facial hair: none, Black, size 4, y 10
        0x00, 0x8A,
        // mole: off, size 4, y 20, x 2
        0x25, 0x04,
        // no creator name
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00};

ByteSpan customMiiBytesAt(const std::size_t offset) {
    return ByteSpan{kCustomMiiBytes}.subspan(offset);
}

template <typename T, typename E>
constexpr bool isError(const std::variant<T, E> &result, const E error) {
    return std::holds_alternative<E>(result) && std::get<E>(result) == error;
}

template <typename T, typename E>
bool isMiiError(const std::variant<T, Mii::Error> &result, const E error) {
    if (!std::holds_alternative<Mii::Error>(result)) {
        return false;
    }
    const auto &miiError{std::get<Mii::Error>(result)};
    return std::holds_alternative<E>(miiError) && std::get<E>(miiError) == error;
}

template <typename T>
bool roundTrips(const T &value) {
    const auto bytes{value.toBytes()};
    const auto parsed{T::fromBytes(bytes)};
    return std::holds_alternative<T>(parsed) && std::get<T>(parsed) == value;
}

std::array<std::uint8_t, Mii::kSize> withBytes(std::array<std::uint8_t, Mii::kSize> bytes,
        const std::size_t offset, const std::vector<std::uint8_t> &replacement) {
    for (std::size_t i{}; i < replacement.size(); ++i) {
        bytes[offset + i] = replacement[i];
    }
    return bytes;
}

void writeBytes(const std::filesystem::path &path, const std::vector<std::uint8_t> &bytes) {
    std::ofstream file{path, std::ios::binary | std::ios::trunc};
    for (const std::uint8_t byte : bytes) {
        file.put(static_cast<char>(byte));
    }
}

} // namespace

static void testBirthday() {
    constexpr auto unset{std::get<Birthday>(Birthday::create(0, 15))};
    assert(unset == Birthday{});
    assert(!unset.month());
    assert(!unset.day());
    assert((unset.toBytes() == std::array<std::uint8_t, 2>{0x00, 0x00}));

    constexpr auto piDay{std::get<Birthday>(Birthday::create(3, 14))};
    assert(piDay.month() == 3);
    assert(piDay.day() == 14);
    assert((piDay.toBytes() == std::array<std::uint8_t, 2>{0x0D, 0xC0}));
    assert(std::get<Birthday>(Birthday::fromBytes(kCustomMiiBytes)) == piDay);

    assert(std::holds_alternative<Birthday>(Birthday::create(2, 29)));
    assert(std::holds_alternative<Birthday>(Birthday::create(12, 31)));
    assert(isError(Birthday::create(2, 30), Birthday::Error::DayInvalid));
    assert(isError(Birthday::create(4, 31), Birthday::Error::DayInvalid));
    assert(isError(Birthday::create(1, 32), Birthday::Error::DayInvalid));
    assert(isError(Birthday::create(5, 0), Birthday::Error::DayInvalid));
    assert(isError(Birthday::create(13, 1), Birthday::Error::MonthInvalid));
    assert(isError(Birthday::fromBytes(std::array<std::uint8_t, 2>{0x3C, 0x20}),
            Birthday::Error::MonthInvalid));

    for (std::uint16_t month{1}; month <= 12; ++month) {
        for (std::uint16_t day{1}; day <= 31; ++day) {
            const auto birthday{Birthday::create(month, day)};
            if (std::holds_alternative<Birthday>(birthday)) {
                assert(roundTrips(std::get<Birthday>(birthday)));
            }
        }
    }
}

static void testBuild() {
    constexpr Build defaultBuild{};
    assert(defaultBuild.height() == 64);
    assert(defaultBuild.weight() == 64);

    assert(std::holds_alternative<Build>(Build::create(0, 0)));
    assert(std::holds_alternative<Build>(Build::create(Build::kMaxHeight, Build::kMaxWeight)));
    assert(isError(Build::create(128, 0), Build::Error::HeightInvalid));
    assert(isError(Build::create(0, 128), Build::Error::WeightInvalid));

    auto build{std::get<Build>(Build::create(100, 20))};
    assert((build.toBytes() == std::array<std::uint8_t, 2>{0x64, 0x14}));
    assert(std::get<Build>(Build::fromBytes(customMiiBytesAt(0x16))) == build);
    assert(isError(Build::fromBytes(std::array<std::uint8_t, 2>{0x80, 0x00}),
            Build::Error::HeightInvalid));
    assert(isError(Build::fromBytes(std::array<std::uint8_t, 2>{0x00, 0xFF}),
            Build::Error::WeightInvalid));

    assert(std::holds_alternative<Build::Error>(build.setHeight(128)));
    assert(std::holds_alternative<Build::Error>(build.setWeight(200)));
    assert(build.height() == 100);
    assert(build.weight() == 20);
    assert(std::holds_alternative<std::monostate>(build.setHeight(127)));
    assert(std::holds_alternative<std::monostate>(build.setWeight(0)));
    assert(build.height() == 127);
    assert(build.weight() == 0);
}

static void testHead() {
    constexpr Head head{HeadShape::Angular, SkinTone::Honey, FaceFeatures::Freckles};
    assert(std::get<Head>(Head::fromBytes(customMiiBytesAt(0x20))) == head);
    assert((head.toBytes() == std::array<std::uint8_t, 2>{0xD0, 0xC0}));

    // Skin tone 6
    assert(isError(Head::fromBytes(std::array<std::uint8_t, 2>{0x18, 0x00}),
            Head::Error::SkinToneInvalid));
    // Face features 12
    assert(isError(Head::fromBytes(std::array<std::uint8_t, 2>{0x03, 0x00}),
            Head::Error::FaceFeaturesInvalid));

    for (std::uint8_t shape{}; shape <= 0x07; ++shape) {
        for (std::uint8_t skinTone{}; skinTone <= 0x05; ++skinTone) {
            for (std::uint8_t features{}; features <= 0x0B; ++features) {
                assert(roundTrips(Head{*headShapeFromByte(shape), *skinToneFromByte(skinTone),
                        *faceFeaturesFromByte(features)}));
            }
        }
    }
    assert(!headShapeFromByte(0x08));
    assert(!skinToneFromByte(0x06));
    assert(!faceFeaturesFromByte(0x0C));
}

static void testHair() {
    constexpr Hair hair{HairType::Afro, HairColor::Blond, true};
    assert(std::get<Hair>(Hair::fromBytes(customMiiBytesAt(0x22))) == hair);
    assert((hair.toBytes() == std::array<std::uint8_t, 2>{0x6D, 0xE0}));

    // Hair type 0x48
    assert(isError(Hair::fromBytes(std::array<std::uint8_t, 2>{0x90, 0x00}),
            Hair::Error::TypeInvalid));

    for (std::uint8_t type{}; type <= 0x47; ++type) {
        for (std::uint8_t color{}; color <= 0x07; ++color) {
            assert(roundTrips(Hair{*hairTypeFromByte(type), *hairColorFromByte(color), false}));
            assert(roundTrips(Hair{*hairTypeFromByte(type), *hairColorFromByte(color), true}));
        }
    }
    assert(!hairTypeFromByte(0x48));
    assert(!hairColorFromByte(0x08));
}

static void testEyebrows() {
    const auto eyebrows{std::get<Eyebrows>(
            Eyebrows::create(11, 8, 12, 3, HairColor::Gray, EyebrowType::Hairy))};
    assert(std::get<Eyebrows>(Eyebrows::fromBytes(customMiiBytesAt(0x24))) ==
            eyebrows);
    assert((eyebrows.toBytes() == std::array<std::uint8_t, 4>{0x92, 0xC0, 0x90, 0x3C}));
    assert(roundTrips(eyebrows));
    assert(roundTrips(Eyebrows{}));

    assert(isError(Eyebrows::create(12, 4, 2, 10, HairColor::Black, EyebrowType::None),
            Eyebrows::Error::RotationInvalid));
    assert(isError(Eyebrows::create(6, 9, 2, 10, HairColor::Black, EyebrowType::None),
            Eyebrows::Error::SizeInvalid));
    assert(isError(Eyebrows::create(6, 4, 13, 10, HairColor::Black, EyebrowType::None),
            Eyebrows::Error::XInvalid));
    assert(isError(Eyebrows::create(6, 4, 2, 2, HairColor::Black, EyebrowType::None),
            Eyebrows::Error::YInvalid));
    assert(isError(Eyebrows::create(6, 4, 2, 19, HairColor::Black, EyebrowType::None),
            Eyebrows::Error::YInvalid));

    // Eyebrow type 0x18
    assert(isError(Eyebrows::fromBytes(std::array<std::uint8_t, 4>{0xC0, 0x00, 0x00, 0x30}),
            Eyebrows::Error::TypeInvalid));
    // Y position 2
    assert(isError(Eyebrows::fromBytes(std::array<std::uint8_t, 4>{0x00, 0x00, 0x00, 0x20}),
            Eyebrows::Error::YInvalid));

    auto edited{eyebrows};
    assert(std::holds_alternative<Eyebrows::Error>(edited.setRotation(12)));
    assert(std::holds_alternative<Eyebrows::Error>(edited.setSize(9)));
    assert(std::holds_alternative<Eyebrows::Error>(edited.setX(13)));
    assert(std::holds_alternative<Eyebrows::Error>(edited.setY(2)));
    assert(edited == eyebrows);
    assert(std::holds_alternative<std::monostate>(edited.setRotation(0)));
    assert(std::holds_alternative<std::monostate>(edited.setSize(0)));
    assert(std::holds_alternative<std::monostate>(edited.setX(0)));
    assert(std::holds_alternative<std::monostate>(edited.setY(18)));
    edited.setEyebrowColor(HairColor::Black);
    edited.setEyebrowType(EyebrowType::None);
    assert(edited ==
            std::get<Eyebrows>(Eyebrows::create(0, 0, 0, 18, HairColor::Black, EyebrowType::None)));
    assert(roundTrips(edited));

    assert(!eyebrowTypeFromByte(0x18));
}

static void testEyes() {
    const auto eyes{
            std::get<Eyes>(Eyes::create(7, 7, 12, 18, EyeColor::Green, EyeType::CrowsFeet))};
    assert(std::get<Eyes>(Eyes::fromBytes(customMiiBytesAt(0x28))) == eyes);
    assert((eyes.toBytes() == std::array<std::uint8_t, 4>{0xBC, 0xF2, 0xAF, 0x80}));
    assert(roundTrips(eyes));
    assert(roundTrips(Eyes{}));

    assert(isError(Eyes::create(8, 4, 2, 12, EyeColor::Black, EyeType::Normal),
            Eyes::Error::RotationInvalid));
    assert(isError(Eyes::create(4, 8, 2, 12, EyeColor::Black, EyeType::Normal),
            Eyes::Error::SizeInvalid));
    assert(isError(Eyes::create(4, 4, 13, 12, EyeColor::Black, EyeType::Normal),
            Eyes::Error::XInvalid));
    assert(isError(Eyes::create(4, 4, 2, 19, EyeColor::Black, EyeType::Normal),
            Eyes::Error::YInvalid));

    // Eye type 0x30
    assert(isError(Eyes::fromBytes(std::array<std::uint8_t, 4>{0xC0, 0x00, 0x00, 0x00}),
            Eyes::Error::TypeInvalid));
    // Eye color 6
    assert(isError(Eyes::fromBytes(std::array<std::uint8_t, 4>{0x08, 0x0C, 0xC0, 0x00}),
            Eyes::Error::ColorInvalid));
    // Y position 19
    assert(isError(Eyes::fromBytes(std::array<std::uint8_t, 4>{0x08, 0x13, 0x00, 0x00}),
            Eyes::Error::YInvalid));
    // X position 13
    assert(isError(Eyes::fromBytes(std::array<std::uint8_t, 4>{0x08, 0x0C, 0x01, 0xA0}),
            Eyes::Error::XInvalid));

    auto edited{eyes};
    assert(std::holds_alternative<Eyes::Error>(edited.setRotation(8)));
    assert(std::holds_alternative<Eyes::Error>(edited.setSize(8)));
    assert(std::holds_alternative<Eyes::Error>(edited.setX(13)));
    assert(std::holds_alternative<Eyes::Error>(edited.setY(19)));
    assert(edited == eyes);
    assert(std::holds_alternative<std::monostate>(edited.setRotation(0)));
    assert(std::holds_alternative<std::monostate>(edited.setSize(0)));
    assert(std::holds_alternative<std::monostate>(edited.setX(0)));
    assert(std::holds_alternative<std::monostate>(edited.setY(0)));
    edited.setEyeColor(EyeColor::Blue);
    edited.setEyeType(EyeType::Dot);
    assert(edited == std::get<Eyes>(Eyes::create(0, 0, 0, 0, EyeColor::Blue, EyeType::Dot)));
    assert(roundTrips(edited));

    assert(!eyeTypeFromByte(0x30));
    assert(!eyeColorFromByte(0x06));
}

static void testNose() {
    const auto nose{std::get<Nose>(Nose::create(18, 8, NoseType::Aquiline))};
    assert(std::get<Nose>(Nose::fromBytes(customMiiBytesAt(0x2C))) == nose);
    assert((nose.toBytes() == std::array<std::uint8_t, 2>{0xB8, 0x90}));
    assert(roundTrips(Nose{}));

    assert(isError(Nose::create(19, 4, NoseType::Normal), Nose::Error::YInvalid));
    assert(isError(Nose::create(9, 9, NoseType::Normal), Nose::Error::SizeInvalid));
    // Nose type 0x0C
    assert(isError(Nose::fromBytes(std::array<std::uint8_t, 2>{0xC4, 0x48}),
            Nose::Error::TypeInvalid));
    // Size 9
    assert(isError(Nose::fromBytes(std::array<std::uint8_t, 2>{0x19, 0x48}),
            Nose::Error::SizeInvalid));
    // Y position 19
    assert(isError(Nose::fromBytes(std::array<std::uint8_t, 2>{0x14, 0x98}),
            Nose::Error::YInvalid));

    auto edited{nose};
    assert(std::holds_alternative<Nose::Error>(edited.setY(19)));
    assert(std::holds_alternative<Nose::Error>(edited.setSize(9)));
    assert(edited == nose);
    assert(std::holds_alternative<std::monostate>(edited.setY(0)));
    assert(std::holds_alternative<std::monostate>(edited.setSize(0)));
    edited.setNoseType(NoseType::Triangle);
    assert(edited == std::get<Nose>(Nose::create(0, 0, NoseType::Triangle)));

    for (std::uint8_t type{}; type <= 0x0B; ++type) {
        assert(roundTrips(std::get<Nose>(Nose::create(9, 4, *noseTypeFromByte(type)))));
    }
    assert(!noseTypeFromByte(0x0C));
}

static void testLips() {
    const auto lips{std::get<Lips>(Lips::create(18, 8, LipsType::WaveAngry, LipsColor::Pink))};
    assert(std::get<Lips>(Lips::fromBytes(customMiiBytesAt(0x2E))) == lips);
    assert((lips.toBytes() == std::array<std::uint8_t, 2>{0x65, 0x12}));
    assert(roundTrips(Lips{}));

    assert(isError(Lips::create(19, 4, LipsType::Neutral, LipsColor::Orange),
            Lips::Error::YInvalid));
    assert(isError(Lips::create(13, 9, LipsType::Neutral, LipsColor::Orange),
            Lips::Error::SizeInvalid));
    // Lips type 0x18
    assert(isError(Lips::fromBytes(std::array<std::uint8_t, 2>{0xC0, 0x8D}),
            Lips::Error::TypeInvalid));
    // Lips color 3
    assert(isError(Lips::fromBytes(std::array<std::uint8_t, 2>{0xBE, 0x8D}),
            Lips::Error::ColorInvalid));

    auto edited{lips};
    assert(std::holds_alternative<Lips::Error>(edited.setY(19)));
    assert(std::holds_alternative<Lips::Error>(edited.setSize(9)));
    assert(edited == lips);
    assert(std::holds_alternative<std::monostate>(edited.setY(0)));
    assert(std::holds_alternative<std::monostate>(edited.setSize(0)));
    edited.setLipsType(LipsType::LipsLarge);
    edited.setLipsColor(LipsColor::Orange);
    assert(edited == std::get<Lips>(Lips::create(0, 0, LipsType::LipsLarge, LipsColor::Orange)));

    for (std::uint8_t type{}; type <= 0x17; ++type) {
        for (std::uint8_t color{}; color <= 0x02; ++color) {
            assert(roundTrips(std::get<Lips>(
                    Lips::create(13, 4, *lipsTypeFromByte(type), *lipsColorFromByte(color)))));
        }
    }
    assert(!lipsTypeFromByte(0x18));
    assert(!lipsColorFromByte(0x03));
}

static void testGlasses() {
    const auto glasses{std::get<Glasses>(
            Glasses::create(20, 7, GlassesType::SemiOpaqueCatEye, GlassesColor::Gray))};
    assert(std::get<Glasses>(Glasses::fromBytes(customMiiBytesAt(0x30))) == glasses);
    assert((glasses.toBytes() == std::array<std::uint8_t, 2>{0x8A, 0xF4}));
    assert(roundTrips(Glasses{}));

    assert(isError(Glasses::create(21, 4, GlassesType::None, GlassesColor::Black),
            Glasses::Error::YInvalid));
    assert(isError(Glasses::create(10, 8, GlassesType::None, GlassesColor::Black),
            Glasses::Error::SizeInvalid));
    // Glasses type 9
    assert(isError(Glasses::fromBytes(std::array<std::uint8_t, 2>{0x90, 0x8A}),
            Glasses::Error::TypeInvalid));
    // Glasses color 6
    assert(isError(Glasses::fromBytes(std::array<std::uint8_t, 2>{0x0C, 0x8A}),
            Glasses::Error::ColorInvalid));
    // Y position 21
    assert(isError(Glasses::fromBytes(std::array<std::uint8_t, 2>{0x00, 0x95}),
            Glasses::Error::YInvalid));

    auto edited{glasses};
    assert(std::holds_alternative<Glasses::Error>(edited.setY(21)));
    assert(std::holds_alternative<Glasses::Error>(edited.setSize(8)));
    assert(edited == glasses);
    assert(std::holds_alternative<std::monostate>(edited.setY(0)));
    assert(std::holds_alternative<std::monostate>(edited.setSize(0)));
    edited.setGlassesType(GlassesType::Square);
    edited.setGlassesColor(GlassesColor::Red);
    assert(edited ==
            std::get<Glasses>(Glasses::create(0, 0, GlassesType::Square, GlassesColor::Red)));

    for (std::uint8_t type{}; type <= 0x08; ++type) {
        for (std::uint8_t color{}; color <= 0x05; ++color) {
            assert(roundTrips(std::get<Glasses>(Glasses::create(10, 4,
                    *glassesTypeFromByte(type), *glassesColorFromByte(color)))));
        }
    }
    assert(!glassesTypeFromByte(0x09));
    assert(!glassesColorFromByte(0x06));
}

static void testFacialHair() {
    const auto facialHair{std::get<FacialHair>(FacialHair::create(BeardType::LionsManeLong,
            MustacheType::Horseshoe, HairColor::Walnut, 8, 16))};
    assert(std::get<FacialHair>(FacialHair::fromBytes(customMiiBytesAt(0x32))) ==
            facialHair);
    assert((facialHair.toBytes() == std::array<std::uint8_t, 2>{0xF7, 0x10}));
    assert(roundTrips(FacialHair{}));

    assert(isError(FacialHair::create(BeardType::None, MustacheType::None, HairColor::Black, 9,
                           10),
            FacialHair::Error::SizeInvalid));
    assert(isError(FacialHair::create(BeardType::None, MustacheType::None, HairColor::Black, 4,
                           17),
            FacialHair::Error::YInvalid));
    // Mustache size 9
    assert(isError(FacialHair::fromBytes(std::array<std::uint8_t, 2>{0x01, 0x2A}),
            FacialHair::Error::SizeInvalid));
    // Mustache y position 17
    assert(isError(FacialHair::fromBytes(std::array<std::uint8_t, 2>{0x00, 0x91}),
            FacialHair::Error::YInvalid));

    auto edited{facialHair};
    assert(std::holds_alternative<FacialHair::Error>(edited.setMustacheSize(9)));
    assert(std::holds_alternative<FacialHair::Error>(edited.setMustacheY(17)));
    assert(edited == facialHair);
    assert(std::holds_alternative<std::monostate>(edited.setMustacheSize(0)));
    assert(std::holds_alternative<std::monostate>(edited.setMustacheY(0)));
    edited.setBeardType(BeardType::Goatee);
    edited.setMustacheType(MustacheType::Pencil);
    edited.setColor(HairColor::Gray);
    assert(edited ==
            std::get<FacialHair>(FacialHair::create(BeardType::Goatee, MustacheType::Pencil,
                    HairColor::Gray, 0, 0)));

    for (std::uint8_t beard{}; beard <= 0x03; ++beard) {
        for (std::uint8_t mustache{}; mustache <= 0x03; ++mustache) {
            assert(roundTrips(std::get<FacialHair>(FacialHair::create(*beardTypeFromByte(beard),
                    *mustacheTypeFromByte(mustache), HairColor::Blond, 4, 10))));
        }
    }
    assert(!beardTypeFromByte(0x04));
    assert(!mustacheTypeFromByte(0x04));
}

static void testMole() {
    const auto mole{std::get<Mole>(Mole::create(true, 16, 30, 8))};
    assert(std::get<Mole>(Mole::fromBytes(customMiiBytesAt(0x34))) == mole);
    assert((mole.toBytes() == std::array<std::uint8_t, 2>{0xC7, 0xA0}));
    assert(roundTrips(Mole{}));

    assert(isError(Mole::create(true, 17, 20, 4), Mole::Error::XInvalid));
    assert(isError(Mole::create(true, 2, 31, 4), Mole::Error::YInvalid));
    assert(isError(Mole::create(true, 2, 20, 9), Mole::Error::SizeInvalid));
    // X position 17
    assert(isError(Mole::fromBytes(std::array<std::uint8_t, 2>{0x25, 0x22}),
            Mole::Error::XInvalid));
    // Y position 31
    assert(isError(Mole::fromBytes(std::array<std::uint8_t, 2>{0x27, 0xC4}),
            Mole::Error::YInvalid));
    // Size 9
    assert(isError(Mole::fromBytes(std::array<std::uint8_t, 2>{0x4D, 0x04}),
            Mole::Error::SizeInvalid));

    auto edited{mole};
    assert(std::holds_alternative<Mole::Error>(edited.setX(17)));
    assert(std::holds_alternative<Mole::Error>(edited.setY(31)));
    assert(std::holds_alternative<Mole::Error>(edited.setSize(9)));
    assert(edited == mole);
    assert(std::holds_alternative<std::monostate>(edited.setX(0)));
    assert(std::holds_alternative<std::monostate>(edited.setY(0)));
    assert(std::holds_alternative<std::monostate>(edited.setSize(0)));
    edited.setHasMole(false);
    assert(edited == std::get<Mole>(Mole::create(false, 0, 0, 0)));
    assert(roundTrips(edited));
}

static void testFavoriteColorAndMiiType() {
    assert(toByte(FavoriteColor::Black) == 0x0B);
    assert(favoriteColorFromByte(0x08) == FavoriteColor::Purple);
    assert(!favoriteColorFromByte(0x0C));

    assert(miiTypeFromByte(0x04) == MiiType::Normal);
    assert(miiTypeFromByte(0x06) == MiiType::Foreign);
    assert(miiTypeFromByte(0x02) == MiiType::Special);
    assert(miiTypeFromByte(0x00) == MiiType::Special);
    for (const std::uint8_t byte : std::array<std::uint8_t, 4>{0x01, 0x03, 0x05, 0x07}) {
        assert(miiTypeFromByte(byte) == MiiType::Normal);
    }
}

static void testDefaultMii() {
    const Mii mii{};
    assert(!mii.isGirl());
    assert(mii.birthday() == Birthday{});
    assert(mii.favoriteColor() == FavoriteColor::Red);
    assert(!mii.isFavorite());
    assert(mii.name() == "no name");
    assert(mii.build() == Build{});
    assert(mii.miiType() == MiiType::Normal);
    assert(mii.creationDate() == std::get<DateTime>(DateTime::create(2006, 1, 1, 0, 0, 8)));
    assert(mii.miiId() == 0x80000002);
    assert(mii.systemId() == 0xECFF82D2);
    assert(!mii.isMingleEnabled());
    assert(!mii.downloaded());
    assert(mii.creatorName().empty());

    assert(mii.rawData() == kDefaultMiiBytes);

    const auto parsed{Mii::createFromBytes(kDefaultMiiBytes)};
    assert(std::holds_alternative<Mii>(parsed));
    assert(std::get<Mii>(parsed) == mii);
    assert(std::get<Mii>(parsed).rawData() == kDefaultMiiBytes);
}

static void testParseMii() {
    const auto parsed{Mii::createFromBytes(kCustomMiiBytes)};
    assert(std::holds_alternative<Mii>(parsed));
    const Mii &mii{std::get<Mii>(parsed)};

    assert(mii.isGirl());
    assert(mii.birthday() == std::get<Birthday>(Birthday::create(3, 14)));
    assert(mii.favoriteColor() == FavoriteColor::Purple);
    assert(mii.isFavorite());
    assert(mii.name() == "Luigi");
    assert(mii.build() == std::get<Build>(Build::create(100, 20)));
    assert(mii.miiType() == MiiType::Foreign);
    assert(mii.miiId() == 0xC123ABCD);
    assert(mii.creationDate().unixTimestamp() == kMiiEpoch + 0x0123ABCD * 4);
    assert(mii.systemId() == 0x89ABCDEF);
    assert(mii.head() == (Head{HeadShape::Angular, SkinTone::Honey, FaceFeatures::Freckles}));
    assert(mii.isMingleEnabled());
    assert(mii.downloaded());
    assert(mii.hair() == (Hair{HairType::Afro, HairColor::Blond, true}));
    assert(mii.eyebrows() ==
            std::get<Eyebrows>(
                    Eyebrows::create(11, 8, 12, 3, HairColor::Gray, EyebrowType::Hairy)));
    assert(mii.eyes() ==
            std::get<Eyes>(Eyes::create(7, 7, 12, 18, EyeColor::Green, EyeType::CrowsFeet)));
    assert(mii.nose() == std::get<Nose>(Nose::create(18, 8, NoseType::Aquiline)));
    assert(mii.lips() ==
            std::get<Lips>(Lips::create(18, 8, LipsType::WaveAngry, LipsColor::Pink)));
    assert(mii.glasses() ==
            std::get<Glasses>(
                    Glasses::create(20, 7, GlassesType::SemiOpaqueCatEye, GlassesColor::Gray)));
    assert(mii.facialHair() ==
            std::get<FacialHair>(FacialHair::create(BeardType::LionsManeLong,
                    MustacheType::Horseshoe, HairColor::Walnut, 8, 16)));
    assert(mii.mole() == std::get<Mole>(Mole::create(true, 16, 30, 8)));
    assert(mii.creatorName() == "マリオ");

    assert(mii.rawData() == kCustomMiiBytes);
}

static void testConstructMii() {
    const Mii constructed{true, std::get<Birthday>(Birthday::create(3, 14)),
            FavoriteColor::Purple, true, "Luigi", std::get<Build>(Build::create(100, 20)),
            MiiType::Foreign, DateTime::fromUnixTimestamp(kMiiEpoch + 0x0123ABCD * 4),
            0x89ABCDEF, Head{HeadShape::Angular, SkinTone::Honey, FaceFeatures::Freckles}, true,
            true, Hair{HairType::Afro, HairColor::Blond, true},
            std::get<Eyebrows>(
                    Eyebrows::create(11, 8, 12, 3, HairColor::Gray, EyebrowType::Hairy)),
            std::get<Eyes>(Eyes::create(7, 7, 12, 18, EyeColor::Green, EyeType::CrowsFeet)),
            std::get<Nose>(Nose::create(18, 8, NoseType::Aquiline)),
            std::get<Lips>(Lips::create(18, 8, LipsType::WaveAngry, LipsColor::Pink)),
            std::get<Glasses>(
                    Glasses::create(20, 7, GlassesType::SemiOpaqueCatEye, GlassesColor::Gray)),
            std::get<FacialHair>(FacialHair::create(BeardType::LionsManeLong,
                    MustacheType::Horseshoe, HairColor::Walnut, 8, 16)),
            std::get<Mole>(Mole::create(true, 16, 30, 8)), "マリオ"};

    assert(constructed.miiId() == 0xC123ABCD);

    const auto parsed{std::get<Mii>(Mii::createFromBytes(kCustomMiiBytes))};
    assert(constructed == parsed);
    assert(constructed.rawData() != parsed.rawData());

    const auto reparsed{Mii::createFromBytes(constructed.rawData())};
    assert(std::holds_alternative<Mii>(reparsed));
    assert(std::get<Mii>(reparsed) == constructed);
    assert(std::get<Mii>(reparsed).rawData() == constructed.rawData());
}

static void testInvalidMiiData() {
    const std::vector<std::uint8_t> tooShort(Mii::kSize - 1);
    const std::vector<std::uint8_t> tooLong(Mii::kSize + 1);
    assert(isMiiError(Mii::createFromBytes(tooShort), Mii::ErrorKind::InvalidLength));
    assert(isMiiError(Mii::createFromBytes(tooLong), Mii::ErrorKind::InvalidLength));

    // Month 13
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x00, {0x34, 0x20})),
            Birthday::Error::MonthInvalid));
    // Favorite color 12
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x01, {0x18})),
            Mii::ErrorKind::FavoriteColorInvalid));
    // Name starting with an unpaired high surrogate
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x02, {0xD8, 0x00})),
            Mii::ErrorKind::NameInvalid));
    // Creator name starting with an unpaired low surrogate
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x36, {0xDC, 0x00})),
            Mii::ErrorKind::NameInvalid));
    // Height 128
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x16, {0x80})),
            Build::Error::HeightInvalid));
    // Skin tone 7
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x20, {0x1C})),
            Head::Error::SkinToneInvalid));
    // Hair type 0x7F
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x22, {0xFE})),
            Hair::Error::TypeInvalid));
    // Eyebrow y position 0
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x26, {0x28, 0x02})),
            Eyebrows::Error::YInvalid));
    // Eye color 7
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x2A, {0xE8})),
            Eyes::Error::ColorInvalid));
    // Nose type 0x0F
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x2C, {0xF4})),
            Nose::Error::TypeInvalid));
    // Lips size 15
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x2E, {0xB9, 0xED})),
            Lips::Error::SizeInvalid));
    // Glasses type 0x0F
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x30, {0xF0})),
            Glasses::Error::TypeInvalid));
    // Mustache y position 31
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x33, {0x9F})),
            FacialHair::Error::YInvalid));
    // Mole x position 31
    assert(isMiiError(Mii::createFromBytes(withBytes(kDefaultMiiBytes, 0x35, {0x3E})),
            Mole::Error::XInvalid));
}

static void testMiiNames() {
    Mii mii{};

    mii.setName("Mario");
    assert(mii.name() == "Mario");
    mii.setName("abcdefghij");
    assert(mii.name() == "abcdefghij");
    // 11 UTF-16 code units
    mii.setName("abcdefghijk");
    assert(mii.name() == "abcdefghij");
    // Not valid UTF-8
    mii.setName("\xFF\xFE");
    assert(mii.name() == "abcdefghij");

    // Characters outside the BMP take two UTF-16 code units each
    const std::string fiveFlags{"\U0001F3C1\U0001F3C1\U0001F3C1\U0001F3C1\U0001F3C1"};
    mii.setName(fiveFlags);
    assert(mii.name() == fiveFlags);
    mii.setName(fiveFlags + "a");
    assert(mii.name() == fiveFlags);
    assert(std::get<Mii>(Mii::createFromBytes(mii.rawData())).name() == fiveFlags);

    mii.setName("");
    assert(mii.name().empty());
    const auto unnamed{mii.rawData()};
    for (std::size_t i{0x02}; i < 0x16; ++i) {
        assert(unnamed[i] == 0x00);
    }

    mii.setCreatorName("マリオ");
    assert(mii.creatorName() == "マリオ");
    mii.setCreatorName("abcdefghijk");
    assert(mii.creatorName() == "マリオ");
    const auto raw{mii.rawData()};
    assert(raw[0x36] == 0x30 && raw[0x37] == 0xDE);
    assert(raw[0x3A] == 0x30 && raw[0x3B] == 0xAA);
    assert(raw[0x3C] == 0x00 && raw[0x3D] == 0x00);

    auto parsed{std::get<Mii>(Mii::createFromBytes(kCustomMiiBytes))};
    parsed.setName("Daisy");
    const auto renamed{parsed.rawData()};
    assert(renamed[0x0E] == 0x00 && renamed[0x0F] == 0x00);
    assert(std::get<Mii>(Mii::createFromBytes(renamed)).name() == "Daisy");
    assert(renamed[0x00] == kCustomMiiBytes[0x00]);
    assert(renamed[0x21] == kCustomMiiBytes[0x21]);
}

static void testMiiIdAndCreationDate() {
    Mii mii{};

    mii.setMiiType(MiiType::Special);
    assert(mii.miiType() == MiiType::Special);
    assert(mii.miiId() == 0x40000002);
    mii.setMiiType(MiiType::Foreign);
    assert(mii.miiId() == 0xC0000002);
    mii.setMiiType(MiiType::Normal);
    assert(mii.miiId() == 0x80000002);

    // 2008-04-10 12:00:00 is 71,755,200 seconds, or 17,938,800 ticks, after the Mii epoch
    const auto date{std::get<DateTime>(DateTime::create(2008, 4, 10, 12, 0, 0))};
    mii.setMiiType(MiiType::Special);
    mii.setCreationDate(date);
    assert(mii.creationDate() == date);
    assert(mii.miiId() == (0x40000000 | 17'938'800));
    assert(mii.miiType() == MiiType::Special);

    const auto parsed{std::get<Mii>(Mii::createFromBytes(mii.rawData()))};
    assert(parsed.miiType() == MiiType::Special);
    assert(parsed.creationDate() == date);
    assert(parsed == mii);

    // Timestamps count in 4 second ticks, so parsed dates round down
    mii.setCreationDate(std::get<DateTime>(DateTime::create(2008, 4, 10, 12, 0, 3)));
    assert(mii.miiId() == (0x40000000 | 17'938'800));
    assert(std::get<Mii>(Mii::createFromBytes(mii.rawData())).creationDate() == date);

    // Dates before the epoch clamp to it
    mii.setCreationDate(std::get<DateTime>(DateTime::create(2000, 1, 1)));
    assert(mii.miiId() == 0x40000000);
}

static void testEditMii() {
    auto mii{std::get<Mii>(Mii::createFromBytes(kCustomMiiBytes))};

    mii.setIsGirl(false);
    mii.setBirthday(Birthday{});
    mii.setFavoriteColor(FavoriteColor::Black);
    mii.setIsFavorite(false);
    mii.setMingleEnabled(false);
    mii.setDownloaded(false);
    mii.setSystemId(0x01020304);
    mii.setEyes(Eyes{});

    const auto raw{mii.rawData()};
    // Invalid bit kept, everything else in the first 2 bytes cleared apart from the color
    assert(raw[0x00] == 0x80);
    assert(raw[0x01] == 0x16);
    assert(raw[0x1C] == 0x01 && raw[0x1D] == 0x02 && raw[0x1E] == 0x03 && raw[0x1F] == 0x04);
    // Unknown head bits kept, mingle off
    assert(raw[0x21] == 0xEE);
    // Default eyes (08 8C 08 40) with the custom Mii's unknown eye bits OR'd back in
    assert(raw[0x28] == 0x08 && raw[0x29] == 0x8C && raw[0x2A] == 0x18 && raw[0x2B] == 0x45);

    const auto reparsed{Mii::createFromBytes(raw)};
    assert(std::holds_alternative<Mii>(reparsed));
    assert(std::get<Mii>(reparsed) == mii);
    assert(!std::get<Mii>(reparsed).isMingleEnabled());
    assert(std::get<Mii>(reparsed).eyes() == Eyes{});

    const auto strayDay{withBytes(kDefaultMiiBytes, 0x00, {0x00, 0xA0})};
    auto unsetBirthday{std::get<Mii>(Mii::createFromBytes(strayDay))};
    assert(unsetBirthday.birthday() == Birthday{});
    assert(unsetBirthday.rawData() == strayDay);

    unsetBirthday.setBirthday(std::get<Birthday>(Birthday::create(3, 10)));
    assert(std::get<Mii>(Mii::createFromBytes(unsetBirthday.rawData())).birthday() ==
            std::get<Birthday>(Birthday::create(3, 10)));
    unsetBirthday.setBirthday(Birthday{});
    assert(unsetBirthday.rawData() == kDefaultMiiBytes);

    auto custom{std::get<Mii>(Mii::createFromBytes(kCustomMiiBytes))};
    custom.setBirthday(std::get<Birthday>(Birthday::create(3, 14)));
    assert(custom.rawData() == kCustomMiiBytes);
}

static void testMiiFiles() {
    const auto directory{std::filesystem::temp_directory_path()};
    const auto miiPath{directory / "librkg_test_mii.mii"};
    const auto rkgPath{directory / "librkg_test_mii.rkg"};
    const auto shortRkgPath{directory / "librkg_test_mii_short.rkg"};

    const auto mii{std::get<Mii>(Mii::createFromBytes(kCustomMiiBytes))};
    assert(std::holds_alternative<std::monostate>(mii.saveToFile(miiPath)));
    assert(std::filesystem::file_size(miiPath) == Mii::kSize);
    const auto loaded{Mii::createFromFile(miiPath)};
    assert(std::holds_alternative<Mii>(loaded));
    assert(std::get<Mii>(loaded).rawData() == kCustomMiiBytes);

    // A ghost file's Mii data sits after its 0x3C byte header, and is followed by more data
    std::vector<std::uint8_t> rkg(0x3C);
    rkg[0] = 'R';
    rkg[1] = 'K';
    rkg[2] = 'G';
    rkg[3] = 'D';
    rkg.insert(rkg.end(), kCustomMiiBytes.begin(), kCustomMiiBytes.end());
    rkg.insert(rkg.end(), {0x12, 0x34, 0x56, 0x78});
    writeBytes(rkgPath, rkg);
    const auto fromGhost{Mii::createFromFile(rkgPath)};
    assert(std::holds_alternative<Mii>(fromGhost));
    assert(std::get<Mii>(fromGhost).rawData() == kCustomMiiBytes);

    rkg.resize(0x3C + Mii::kSize - 1);
    writeBytes(shortRkgPath, rkg);
    assert(isMiiError(Mii::createFromFile(shortRkgPath), Mii::ErrorKind::InvalidLength));

    assert(isMiiError(Mii::createFromFile(directory / "librkg_test_mii_missing.mii"),
            Mii::ErrorKind::IOError));
    assert(isMiiError(mii.saveToFile(directory / "librkg_missing_directory" / "mii.mii"),
            Mii::ErrorKind::IOError));

    std::filesystem::remove(miiPath);
    std::filesystem::remove(rkgPath);
    std::filesystem::remove(shortRkgPath);
}

void testMii() {
    testBirthday();
    testBuild();
    testHead();
    testHair();
    testEyebrows();
    testEyes();
    testNose();
    testLips();
    testGlasses();
    testFacialHair();
    testMole();
    testFavoriteColorAndMiiType();
    testDefaultMii();
    testParseMii();
    testConstructMii();
    testInvalidMiiData();
    testMiiNames();
    testMiiIdAndCreationDate();
    testEditMii();
    testMiiFiles();
}
