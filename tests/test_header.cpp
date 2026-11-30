#include "test_header.hpp"
#include <cassert>
#include <fstream>
#include <iostream>
#include <iterator>
#include <variant>
#include <vector>

using namespace rkg::header;
using namespace rkg::header::mii;

/// @brief Returns the path of a file in the test_ghosts directory, searching upward from the
/// current directory so the tests can run from the repository root, build/, or test_ghosts/
static std::filesystem::path ghostPath(const std::string &name) {
    static const std::filesystem::path ghostsDirectory{[] {
        std::filesystem::path directory{std::filesystem::current_path()};
        while (true) {
            if (std::filesystem::is_directory(directory / "test_ghosts")) {
                return directory / "test_ghosts";
            }
            if (directory == directory.parent_path()) {
                return std::filesystem::current_path();
            }
            directory = directory.parent_path();
        }
    }()};
    return ghostsDirectory / name;
}

static Header loadHeader(const std::string &name) {
    return std::get<Header>(Header::createFromFile(ghostPath(name)));
}

static std::vector<std::uint8_t> readBytes(const std::string &name) {
    std::ifstream file{ghostPath(name), std::ios::binary};
    return {std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}};
}

void assertJcHeader(const Header &header) {
    // General ghost info
    assert(header.finishTime().minutes() == 1);
    assert(header.finishTime().seconds() == 3);
    assert(header.finishTime().milliseconds() == 904);
    assert(header.finishTime().totalMilliseconds() == 63904);
    assert(header.slotId() == SlotId::LuigiCircuit);
    assert(header.combo().vehicle() == combo::Vehicle::WarioBike);
    assert(header.combo().character() == combo::Character::KingBoo);
    assert(header.dateSet() == std::get<Date>(Date::create(2025, 11, 12)));
    assert(header.controller() == Controller::Classic);
    assert(header.isCompressed());
    assert(header.ghostType() == GhostType::ExpertStaff);
    assert(header.isAutomaticDrift());
    assert(header.driftType() == DriftType::Automatic);
    assert(header.decompressedInputDataLength() == 1856);
    assert(header.lapCount() == 3);
    assert(header.lapSplitTimes()[0].totalMilliseconds() == 25540);
    assert(header.lapSplitTimes()[1].totalMilliseconds() == 19127);
    assert(header.lapSplitTimes()[2].totalMilliseconds() == 19237);
    assert(header.location().country() == location::Country::NotSet);
    assert(header.location().subregion() == location::Subregion{});

    // Mii data
    const Mii &mii{header.mii()};
    assert(!mii.isGirl());
    assert(mii.birthday().month() == 1);
    assert(mii.birthday().day() == 1);
    assert(mii.favoriteColor() == FavoriteColor::ForestGreen);
    assert(mii.name() == "JC");
    assert(mii.build().height() == 127);
    assert(mii.build().weight() == 127);

    assert(mii.miiId() == 0x893EF2FB);
    assert(mii.systemId() == 0x689EC992);

    assert(mii.head().shape() == HeadShape::Large);
    assert(mii.head().skinTone() == SkinTone::Natural);
    assert(mii.head().faceFeatures() == FaceFeatures::None);

    assert(!mii.isMingleEnabled());
    assert(!mii.downloaded());

    assert(mii.hair().hairType() == HairType::NormalLong);
    assert(mii.hair().hairColor() == HairColor::PhilippineBrown);
    assert(!mii.hair().isFlipped());

    assert(mii.eyebrows().eyebrowType() == EyebrowType::None);
    assert(mii.eyebrows().rotation() == 5);
    assert(mii.eyebrows().eyebrowColor() == HairColor::Chocolate);
    assert(mii.eyebrows().size() == 4);
    assert(mii.eyebrows().y() == 10);
    assert(mii.eyebrows().x() == 2);

    assert(mii.eyes().eyeType() == EyeType::DotAngry);
    assert(mii.eyes().rotation() == 4);
    assert(mii.eyes().y() == 9);
    assert(mii.eyes().eyeColor() == EyeColor::Black);
    assert(mii.eyes().size() == 6);
    assert(mii.eyes().x() == 1);

    assert(mii.nose().noseType() == NoseType::Dot);
    assert(mii.nose().size() == 0);
    assert(mii.nose().y() == 8);

    assert(mii.lips().lipsType() == LipsType::WaveAngry);
    assert(mii.lips().lipsColor() == LipsColor::Orange);
    assert(mii.lips().size() == 7);
    assert(mii.lips().y() == 6);

    assert(mii.glasses().glassesType() == GlassesType::None);
    assert(mii.glasses().glassesColor() == GlassesColor::Black);
    assert(mii.glasses().size() == 4);
    assert(mii.glasses().y() == 10);

    assert(mii.facialHair().mustacheType() == MustacheType::None);
    assert(mii.facialHair().beardType() == BeardType::None);
    assert(mii.facialHair().color() == HairColor::Black);
    assert(mii.facialHair().mustacheSize() == 4);
    assert(mii.facialHair().mustacheY() == 10);

    assert(!mii.mole().hasMole());
    assert(mii.mole().size() == 4);
    assert(mii.mole().y() == 20);
    assert(mii.mole().x() == 2);

    assert(mii.creatorName() == "JC");

    assert(header.miiCrc16() == 0x06F4);
}

static void printRkgHeader() {
    const auto header{loadHeader("vanilla8laps.rkg")};

    std::cout << "Track: " << header.slotId() << '\n';
    std::cout << "Time: " << header.finishTime() << '\n';
    std::cout << "Date set: " << header.dateSet() << '\n';
    std::cout << "Player: " << header.mii().name() << '\n';
    std::cout << "Country: " << header.location().country() << '\n';
    std::cout << "Subregion: " << header.location().subregion() << '\n';
    std::cout << "Controller: " << header.controller() << '\n';
    std::cout << "Combo: " << header.combo() << " (" << header.driftType() << " Drift)\n";
    std::cout << "Ghost type: " << header.ghostType() << '\n';
    std::cout << "Input data compressed? " << std::boolalpha << header.isCompressed() << '\n';
    std::cout << "Decompressed input data length: " << header.decompressedInputDataLength() << '\n';
    std::cout << "Total lap count: " << header.lapCount() << "\n\n";

    const auto lapSplitTimes{header.lapSplitTimes()};
    for (std::size_t i{}; i < lapSplitTimes.size(); ++i) {
        std::cout << "Lap " << i + 1 << ": " << lapSplitTimes[i] << '\n';
    }
}

static void testNineLaps() {
    const auto rkgData{readBytes("9laps_test.rkg")};
    const auto header{
            std::get<Header>(Header::createFromBytes(rkg::ByteSpan{rkgData}.first(0x88)))};

    const auto lapSplitTimes{header.lapSplitTimes()};
    for (std::size_t i{}; i < lapSplitTimes.size(); ++i) {
        std::cout << "Lap " << i + 1 << ": " << lapSplitTimes[i] << '\n';
    }
    std::cout << "\nTotal time: " << header.finishTime() << '\n';

    assert(header.lapCount() == 9);
    assert(lapSplitTimes.size() == 9);
}

static void testHeaderErrors() {
    std::array<std::uint8_t, 0x88> notRkgd{};
    notRkgd[0] = 'X';
    notRkgd[1] = 'X';
    notRkgd[2] = 'X';
    notRkgd[3] = 'X';
    assert(std::get<Header::ErrorKind>(std::get<Header::Error>(Header::createFromBytes(notRkgd))) ==
            Header::ErrorKind::NotRKGD);

    const std::array<std::uint8_t, 0x87> wrongSize{};
    assert(std::get<Header::ErrorKind>(std::get<Header::Error>(
                   Header::createFromBytes(wrongSize))) == Header::ErrorKind::NotCorrectSize);

    assert(std::get<Header::ErrorKind>(std::get<Header::Error>(Header::createFromFile(
                   ghostPath("does not exist.rkg")))) == Header::ErrorKind::IOError);
}

static void testHeaderFromFile() {
    const auto header{loadHeader("JC_LC_Compressed.rkg")};
    assertJcHeader(header);

    // The raw data persists
    const auto raw{readBytes("JC_LC_Compressed.rkg")};
    const auto parsed{std::get<Header>(Header::createFromBytes(rkg::ByteSpan{raw}.first(0x88)))};
    const auto rawHeader{parsed.rawData()};
    for (std::size_t i{}; i < Header::kSize; ++i) {
        assert(rawHeader[i] == raw[i]);
    }

    // The Mii CRC-16 is computed from the Mii, and matches the stored value
    assert(header.miiCrc16() == 0x06F4);
    assert(header.miiCrc16() == header.miiCrc16());

    assert(header.lapSplitTimes().size() == 3);
    assert(std::get<InGameTime>(header.lapSplitTime(0)).totalMilliseconds() == 25540);
    assert(std::get<InGameTime>(header.lapSplitTime(1)).totalMilliseconds() == 19127);
    assert(std::get<InGameTime>(header.lapSplitTime(2)).totalMilliseconds() == 19237);
    assert(std::get<Header::ErrorKind>(std::get<Header::Error>(header.lapSplitTime(3))) ==
            Header::ErrorKind::LapSplitIndexError);

    InGameTime total{};
    for (const InGameTime &lap : header.lapSplitTimes()) {
        total += lap;
    }
    assert(total.totalMilliseconds() == header.finishTime().totalMilliseconds());

    const auto nineLaps{loadHeader("9laps_test.rkg")};
    assert(nineLaps.lapCount() == 9);
    assert(nineLaps.lapSplitTimes().size() == 9);
}

static Header reparse(const Header &header) {
    return std::get<Header>(Header::createFromBytes(header.rawData()));
}

static void testHeaderSetters() {
    auto header{loadHeader("JC_LC_Compressed.rkg")};

    header.setFinishTime(std::get<InGameTime>(InGameTime::create(2, 0, 0)));
    assert(header.finishTime().totalMilliseconds() == 120000);
    assert(reparse(header).finishTime().totalMilliseconds() == 120000);

    header.setSlotId(SlotId::RainbowRoad);
    assert(header.slotId() == SlotId::RainbowRoad);
    assert(reparse(header).slotId() == SlotId::RainbowRoad);

    header.setController(Controller::WiiWheel);
    assert(header.controller() == Controller::WiiWheel);
    assert(reparse(header).controller() == Controller::WiiWheel);

    header.setGhostType(GhostType::WorldRecord);
    assert(reparse(header).ghostType() == GhostType::WorldRecord);

    header.setAutomaticDrift(false);
    assert(!reparse(header).isAutomaticDrift());

    header.setLapSplitTime(0, std::get<InGameTime>(InGameTime::create(0, 20, 0)));
    assert(std::get<InGameTime>(reparse(header).lapSplitTime(0)).totalMilliseconds() == 20000);

    // Setting a lap split out of bounds does nothing
    const auto originalTime{std::get<InGameTime>(header.lapSplitTime(0)).totalMilliseconds()};
    header.setLapSplitTime(99, std::get<InGameTime>(InGameTime::create(0, 1, 0)));
    assert(std::get<InGameTime>(header.lapSplitTime(0)).totalMilliseconds() == originalTime);
}

static void testMii() {
    const auto mii{std::get<Mii>(Mii::createFromFile(ghostPath("4TB\xEF\x81\xA2MrBean.miigx")))};
    static_cast<void>(mii);

    const auto raw{readBytes("JC_LC_Compressed.rkg")};
    const auto rkgMii{std::get<Mii>(Mii::createFromFile(ghostPath("JC_LC_Compressed.rkg")))};
    const auto rawMii{rkgMii.rawData()};
    for (std::size_t i{}; i < Mii::kSize; ++i) {
        assert(rawMii[i] == raw[0x3C + i]);
    }
    assert(rkgMii == loadHeader("JC_LC_Compressed.rkg").mii());

    // The default Mii
    const auto noName{loadHeader("rMC3_no name_1m19s817.rkg")};
    assert(noName.mii() == Mii{});

    // Names longer than 10 characters are ignored
    auto renamed{rkgMii};
    renamed.setName("Waluigi Time");
    assert(renamed.name() == "JC");
    renamed.setName("\xE2\x98\x86ROK\xE2\x98\x86Ken");
    assert(renamed.name() == "\xE2\x98\x86ROK\xE2\x98\x86Ken");
    const auto reparsed{std::get<Mii>(Mii::createFromBytes(renamed.rawData()))};
    assert(reparsed.name() == "\xE2\x98\x86ROK\xE2\x98\x86Ken");

    // Changing the type and creation date update the Mii ID
    renamed.setMiiType(MiiType::Special);
    assert(renamed.miiId() >> 29 == toByte(MiiType::Special));
    const auto creationDate{std::get<rkg::DateTime>(rkg::DateTime::create(2023, 10, 27))};
    renamed.setCreationDate(creationDate);
    assert(std::get<Mii>(Mii::createFromBytes(renamed.rawData())).creationDate() == creationDate);

    std::array<std::uint8_t, 0x49> tooShort{};
    assert(std::get<Mii::ErrorKind>(std::get<Mii::Error>(Mii::createFromBytes(tooShort))) ==
            Mii::ErrorKind::InvalidLength);

    // Mii parts validate their ranges
    assert(std::holds_alternative<Birthday>(Birthday::create(0, 0)));
    assert(!std::get<Birthday>(Birthday::create(0, 0)).month());
    assert(std::get<Birthday::Error>(Birthday::create(4, 0)) == Birthday::Error::DayInvalid);
    assert(std::get<Birthday::Error>(Birthday::create(4, 31)) == Birthday::Error::DayInvalid);
    assert(std::get<Birthday::Error>(Birthday::create(13, 1)) == Birthday::Error::MonthInvalid);
    assert(std::holds_alternative<Birthday>(Birthday::create(2, 29)));
    assert(std::get<Build::Error>(Build::create(128, 0)) == Build::Error::HeightInvalid);
    assert(std::get<Eyebrows::Error>(Eyebrows::create(4, 3, 1, 2, HairColor::Black,
                   EyebrowType::None)) == Eyebrows::Error::YInvalid);
    assert(std::get<Eyes::Error>(Eyes::create(8, 3, 1, 2, EyeColor::Black, EyeType::Normal)) ==
            Eyes::Error::RotationInvalid);
    assert(std::get<Mole::Error>(Mole::create(true, 17, 0, 0)) == Mole::Error::XInvalid);
}

void testMalformedGhosts() {
    auto header{Header::createFromFile(ghostPath("malformed_ghost_1.rkg"))};
    assert(std::holds_alternative<Header::Error>(header));
    assert(std::holds_alternative<Header::ErrorKind>(std::get<Header::Error>(header)));
    assert(std::get<Header::ErrorKind>(std::get<Header::Error>(header)) == Header::ErrorKind::MalformedData);
}

void testHeader() {
    printRkgHeader();
    testNineLaps();
    testHeaderErrors();
    testHeaderFromFile();
    testHeaderSetters();
    testMalformedGhosts();
    testMii();
}
