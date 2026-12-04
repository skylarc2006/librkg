#include "test_ghost.hpp"
#include "test_header.hpp"
#include "test_helpers.hpp"
#include <cassert>
#include <iostream>
#include <rkg/Crc.hpp>
#include <rkg/Ghost.hpp>
#include <rkg/detail/Bits.hpp>
#include <variant>

using namespace rkg;
using namespace rkg::header;
using namespace rkg::header::mii;
using rkg::input::ControllerInput;
using rkg::input::DPadButton;
using rkg::input::DriftFlag;
using rkg::input::InputData;
using rkg::input::StickInput;

static Ghost loadGhost(const std::string &name) {
    return std::get<Ghost>(Ghost::createFromFile(ghostPath(name)));
}

static std::vector<std::uint8_t> rawData(Ghost &ghost) {
    return std::get<std::vector<std::uint8_t>>(ghost.rawData());
}

static InputData singleInput(const bool accelerator, const bool compressed) {
    const ControllerInput input{accelerator, false, false, DriftFlag::AutoDetect, false, false,
            false, DPadButton::None, std::get<StickInput>(StickInput::create(7, 7)), 100};
    return std::get<InputData>(InputData::create({input}, compressed));
}

static void testFullGhost() {
    const auto ghost{loadGhost("JC_LC_Compressed.rkg")};
    assertJcHeader(ghost.header());

    // Input data
    assert(ghost.inputData().faceButtonInputCount() == 0x18);
    assert(ghost.inputData().stickInputCount() == 0x037B);
    assert(ghost.inputData().dpadButtonInputCount() == 0x09);
    assert(ghost.inputData().controllerInputs().size() == 907);
    assert(!ghost.inputData().containsIllegalBrakeOrDriftInputs());
    for (const ControllerInput &input : ghost.inputData().controllerInputs()) {
        assert(!input.stick().isImpossible(ghost.header().controller()));
    }

    // CTGP footer
    assert(ghost.footer() && ghost.footer()->isCtgp());
}

static void printFullGhost() {
    const auto ghost{loadGhost("2m04s292_\xE2\x98\x86ROK\xE2\x98\x86Ken.rkg")};
    const Header &header{ghost.header()};

    std::cout << std::boolalpha;
    std::cout << "Finish Time: " << header.finishTime() << '\n';
    std::cout << "Player: " << header.mii().name() << '\n';
    std::cout << "Slot ID: " << header.slotId() << '\n';
    std::cout << "Vehicle: " << header.combo().vehicle() << '\n';
    std::cout << "Character: " << header.combo().character() << '\n';
    std::cout << "Date Set: " << header.dateSet() << '\n';
    std::cout << "Controller: " << header.controller() << '\n';
    std::cout << "Is Compressed: " << header.isCompressed() << '\n';
    std::cout << "Ghost Type: " << header.ghostType() << '\n';
    std::cout << "Is Automatic Drift: " << header.isAutomaticDrift() << '\n';
    std::cout << "Decompressed Input Data Length: " << header.decompressedInputDataLength() << '\n';
    std::cout << "Lap Count: " << header.lapCount() << '\n';
    const auto lapSplitTimes{header.lapSplitTimes()};
    for (std::size_t i{}; i < lapSplitTimes.size(); ++i) {
        std::cout << "Lap " << i + 1 << " Split Time: " << lapSplitTimes[i] << '\n';
    }
    std::cout << "Shroomstrat: " << ghost.shroomstrat() << '\n';
    std::cout << "Country: " << header.location().country() << '\n';
    std::cout << "Subregion: " << header.location().subregion() << '\n';

    const auto &inputData{ghost.inputData()};
    std::cout << "Face Button Input Count: " << inputData.faceButtonInputCount() << '\n';
    std::cout << "Stick Input Count: " << inputData.stickInputCount() << '\n';
    std::cout << "DPad Button Input Count: " << inputData.dpadButtonInputCount() << '\n';
    std::cout << "Controller Inputs: " << inputData.controllerInputs().size() << '\n';
    std::cout << "Contains Illegal Brake or Drift Inputs: "
              << inputData.containsIllegalBrakeOrDriftInputs() << '\n';

    std::size_t impossibleStickInputs{};
    for (const ControllerInput &input : inputData.controllerInputs()) {
        if (input.stick().isImpossible(header.controller())) {
            ++impossibleStickInputs;
        }
    }
    std::cout << "Impossible Stick Inputs: " << impossibleStickInputs << '\n';
    std::cout << "Has CTGP Footer: " << (ghost.footer() && ghost.footer()->isCtgp()) << '\n';
    std::cout << std::noboolalpha;
}

static void testWriteToGhost() {
    auto ghost{loadGhost("JC_LC_Compressed.rkg")};
    assertJcHeader(ghost.header());

    // Modify fields
    Header &header{ghost.header()};
    header.setFinishTime(std::get<InGameTime>(InGameTime::create(1, 37, 999)));
    header.setSlotId(SlotId::DryDryRuins);
    header.setCombo(std::get<combo::Combo>(
            combo::Combo::create(combo::Character::Toad, combo::Vehicle::BlueFalcon)));
    header.setDateSet(std::get<Date>(Date::create(2018, 12, 25)));
    header.setController(Controller::GameCube);
    ghost.setInputDataCompressed(false);
    header.setGhostType(GhostType::Friend23);
    header.setAutomaticDrift(false);
    header.setLapSplitTime(0, std::get<InGameTime>(InGameTime::create(0, 6, 741)));
    header.setLapSplitTime(1, std::get<InGameTime>(InGameTime::create(0, 42, 69)));
    header.setLapSplitTime(2, std::get<InGameTime>(InGameTime::create(0, 21, 910)));
    header.setLocation(*location::Location::find(toByte(location::Country::UnitedStates),
            toByte(location::UnitedStatesSubregion::California), std::nullopt));

    Mii &mii{header.mii()};
    mii.setIsGirl(true);
    mii.setBirthday(std::get<Birthday>(Birthday::create(4, 20)));
    mii.setFavoriteColor(FavoriteColor::Red);
    mii.setName("DUMBASS");
    mii.setBuild(std::get<Build>(Build::create(100, 50)));
    mii.setMiiType(MiiType::Foreign);
    mii.setCreationDate(std::get<DateTime>(DateTime::create(2023, 10, 27)));
    mii.setSystemId(0x453AE846);
    mii.setHead(Head{HeadShape::Rounded, SkinTone::Honey, FaceFeatures::Freckles});
    mii.setMingleEnabled(true);
    mii.setDownloaded(true);
    mii.setHair(Hair{HairType::NormalMedium, HairColor::Black, true});
    mii.setEyebrows(std::get<Eyebrows>(
            Eyebrows::create(4, 3, 1, 9, HairColor::Black, EyebrowType::RoundedMedium)));
    mii.setEyes(std::get<Eyes>(Eyes::create(3, 5, 0, 8, EyeColor::Brown, EyeType::Normal)));
    mii.setNose(std::get<Nose>(Nose::create(7, 1, NoseType::Normal)));
    mii.setLips(std::get<Lips>(Lips::create(5, 6, LipsType::Neutral, LipsColor::Red)));
    mii.setGlasses(
            std::get<Glasses>(Glasses::create(9, 3, GlassesType::Square, GlassesColor::Brown)));
    mii.setFacialHair(std::get<FacialHair>(FacialHair::create(BeardType::GoateeLong,
            MustacheType::Pencil, HairColor::Walnut, 3, 9)));
    mii.setMole(std::get<Mole>(Mole::create(true, 3, 19, 3)));
    mii.setCreatorName("IDIOT");

    // New ghost asserts
    assert(std::holds_alternative<std::monostate>(ghost.updateGhostSha1()));
    auto reparsed{std::get<Ghost>(Ghost::createFromBytes(rawData(ghost)))};
    const Header &newHeader{reparsed.header()};

    assert(newHeader.finishTime().minutes() == 1);
    assert(newHeader.finishTime().seconds() == 37);
    assert(newHeader.finishTime().milliseconds() == 999);
    assert(newHeader.finishTime().totalMilliseconds() == 97999);
    assert(newHeader.slotId() == SlotId::DryDryRuins);
    assert(newHeader.combo().vehicle() == combo::Vehicle::BlueFalcon);
    assert(newHeader.combo().character() == combo::Character::Toad);
    assert(newHeader.dateSet() == std::get<Date>(Date::create(2018, 12, 25)));
    assert(newHeader.controller() == Controller::GameCube);
    assert(!newHeader.isCompressed());
    assert(newHeader.ghostType() == GhostType::Friend23);
    assert(!newHeader.isAutomaticDrift());
    assert(newHeader.decompressedInputDataLength() == 1856);
    assert(newHeader.lapCount() == 3);
    assert(newHeader.lapSplitTimes()[0].totalMilliseconds() == 6741);
    assert(newHeader.lapSplitTimes()[1].totalMilliseconds() == 42069);
    assert(newHeader.lapSplitTimes()[2].totalMilliseconds() == 21910);
    assert(newHeader.location().country() == location::Country::UnitedStates);
    assert(newHeader.location().subregion() ==
            location::Subregion{location::UnitedStatesSubregion::California});

    const Mii &newMii{newHeader.mii()};
    assert(newMii.isGirl());
    assert(newMii.birthday().month() == 4);
    assert(newMii.birthday().day() == 20);
    assert(newMii.favoriteColor() == FavoriteColor::Red);
    assert(newMii.name() == "DUMBASS");
    assert(newMii.build().height() == 100);
    assert(newMii.build().weight() == 50);
    assert(newMii.miiType() == MiiType::Foreign);
    assert(newMii.creationDate() == std::get<DateTime>(DateTime::create(2023, 10, 27)));
    assert(newMii.systemId() == 0x453AE846);
    assert(newMii.head().shape() == HeadShape::Rounded);
    assert(newMii.head().skinTone() == SkinTone::Honey);
    assert(newMii.head().faceFeatures() == FaceFeatures::Freckles);
    assert(newMii.isMingleEnabled());
    assert(newMii.downloaded());
    assert(newMii.hair().hairType() == HairType::NormalMedium);
    assert(newMii.hair().hairColor() == HairColor::Black);
    assert(newMii.hair().isFlipped());
    assert(newMii.eyebrows().eyebrowType() == EyebrowType::RoundedMedium);
    assert(newMii.eyebrows().rotation() == 4);
    assert(newMii.eyebrows().eyebrowColor() == HairColor::Black);
    assert(newMii.eyebrows().size() == 3);
    assert(newMii.eyebrows().y() == 9);
    assert(newMii.eyebrows().x() == 1);
    assert(newMii.eyes().eyeType() == EyeType::Normal);
    assert(newMii.eyes().rotation() == 3);
    assert(newMii.eyes().y() == 8);
    assert(newMii.eyes().eyeColor() == EyeColor::Brown);
    assert(newMii.eyes().size() == 5);
    assert(newMii.eyes().x() == 0);
    assert(newMii.nose().noseType() == NoseType::Normal);
    assert(newMii.nose().size() == 1);
    assert(newMii.nose().y() == 7);
    assert(newMii.lips().lipsType() == LipsType::Neutral);
    assert(newMii.lips().lipsColor() == LipsColor::Red);
    assert(newMii.lips().size() == 6);
    assert(newMii.lips().y() == 5);
    assert(newMii.glasses().glassesType() == GlassesType::Square);
    assert(newMii.glasses().glassesColor() == GlassesColor::Brown);
    assert(newMii.glasses().size() == 3);
    assert(newMii.glasses().y() == 9);
    assert(newMii.facialHair().mustacheType() == MustacheType::Pencil);
    assert(newMii.facialHair().beardType() == BeardType::GoateeLong);
    assert(newMii.facialHair().color() == HairColor::Walnut);
    assert(newMii.facialHair().mustacheSize() == 3);
    assert(newMii.facialHair().mustacheY() == 9);
    assert(newMii.mole().hasMole());
    assert(newMii.mole().size() == 3);
    assert(newMii.mole().y() == 19);
    assert(newMii.mole().x() == 3);
    assert(newMii.creatorName() == "IDIOT");

    assert(std::holds_alternative<std::monostate>(
            reparsed.saveToFile(ghostPath("JC_transformed_ghost.rkg"))));
}

static void printCurrentWrGhosts() {
    std::cout << "WR ghosts with anti-TAS deliberately disabled:\n";

    for (const auto &track : std::filesystem::directory_iterator{ghostPath("current_wr_ghosts")}) {
        for (const auto &entry : std::filesystem::directory_iterator{track.path()}) {
            const auto ghost{Ghost::createFromBytes(readBytes(entry.path()))};
            if (!std::holds_alternative<Ghost>(ghost)) {
                continue;
            }
            const auto &parsed{std::get<Ghost>(ghost)};
            if (!parsed.footer() || !parsed.footer()->isCtgp()) {
                continue;
            }
            const auto disabled{parsed.footer()->ctgpFooter()->antiTasDeliberatelyDisabled()};
            if (disabled && *disabled) {
                std::cout << parsed.header().slotId() << " - " << parsed.header().finishTime()
                          << " by " << parsed.header().mii().name() << '\n';
            }
        }
    }
}

static void assertResaveIdentical(const std::string &name, const std::string &resaveName) {
    auto ghost1{loadGhost(name)};
    assert(std::holds_alternative<std::monostate>(ghost1.saveToFile(ghostPath(resaveName))));
    auto ghost2{std::get<Ghost>(Ghost::createFromFile(ghostPath(resaveName)))};

    assert(ghost1.header().rawData() == ghost2.header().rawData());
    assert(std::get<std::vector<std::uint8_t>>(ghost1.inputData().rawData()) ==
            std::get<std::vector<std::uint8_t>>(ghost2.inputData().rawData()));
    assert(std::get<std::uint32_t>(ghost1.fileCrc32()) ==
            std::get<std::uint32_t>(ghost2.fileCrc32()));
    assert(ghost1.footer()->rawData() == ghost2.footer()->rawData());
}

static void testResaves() {
    assertResaveIdentical("02m42s5850962 Daelyn.rkg", "02m42s5850962 Daelyn_resave.rkg");
    assertResaveIdentical("mc_glitch_sp.rkg", "mc_glitch_sp_resave.rkg");

    // An unmodified ghost re-serializes to its original bytes
    for (const char *name : {"JC_LC_Compressed.rkg", "02m42s5850962 Daelyn.rkg"}) {
        auto ghost{loadGhost(name)};
        assert(rawData(ghost) == readBytes(ghostPath(name)));
    }
}

static void testKenRestoration() {
    const auto kenHeader{loadGhost("ken mii and other data.rkg")};
    auto ken204292Ghost{loadGhost("ken 2 04 292 input data.rkg")};

    ken204292Ghost.header().setDateSet(std::get<Date>(Date::create(2012, 3, 5)));
    ken204292Ghost.header().setController(Controller::Nunchuk);
    ken204292Ghost.header().setGhostType(kenHeader.header().ghostType());
    ken204292Ghost.header().setLocation(kenHeader.header().location());
    ken204292Ghost.header().setMii(kenHeader.header().mii());
    ken204292Ghost.setInputDataCompressed(true);

    const auto path{ghostPath("2m04s292_" + ken204292Ghost.header().mii().name() + ".rkg")};
    assert(std::holds_alternative<std::monostate>(ken204292Ghost.saveToFile(path)));

    // The restoration matches the restored ghost in the test ghosts
    assert(readBytes(path) == readBytes(ghostPath("2m04s292_\xE2\x98\x86ROK\xE2\x98\x86Ken.rkg")));
}

static void testGhostErrors() {
    const std::array<std::uint8_t, 0x8F> tooShort{};
    assert(std::get<Ghost::ErrorKind>(std::get<Ghost::Error>(Ghost::createFromBytes(tooShort))) ==
            Ghost::ErrorKind::DataLengthTooShort);
    assert(std::get<Ghost::ErrorKind>(std::get<Ghost::Error>(Ghost::createFromFile(
                   ghostPath("does not exist.rkg")))) == Ghost::ErrorKind::IOError);
}

static void testGhostFromFile() {
    const auto ctgpGhost{loadGhost("JC_LC_Compressed.rkg")};
    assert(ctgpGhost.footer() && ctgpGhost.footer()->isCtgp());
    assert(ctgpGhost.shouldPreserveExternalFooter());

    const auto spGhost{loadGhost("spv5.rkg")};
    assert(spGhost.footer() && spGhost.footer()->isSp());

    assert(loadGhost("ghost2_comp_00.rkg").header().location().country() ==
            location::Country::SouthKorea);
    assert(loadGhost("0m00s000.rkg").header().finishTime().totalMilliseconds() == 0);

    const auto nineLaps{loadGhost("9laps_test.rkg")};
    assert(nineLaps.header().lapCount() == 9);
    assert(nineLaps.header().lapSplitTimes().size() == 9);
}

static void testNewGhost() {
    const auto header{std::get<Header>(Header::createFromFile(ghostPath("JC_LC_Compressed.rkg")))};

    const Ghost ghost{header, singleInput(true, false)};
    assert(!ghost.footer());
    assert(!ghost.shouldPreserveExternalFooter());
    assert(!ghost.header().isCompressed());

    assert(Ghost(header, singleInput(true, true)).header().isCompressed());

    const auto inputData{singleInput(true, false)};
    const auto expectedLength{static_cast<std::uint16_t>(8 + inputData.faceButtonInputCount() * 2 +
            inputData.stickInputCount() * 2 + inputData.dpadButtonInputCount() * 2)};
    assert(Ghost(header, inputData).header().decompressedInputDataLength() == expectedLength);
}

static void testGhostCrcs() {
    auto ghost{loadGhost("JC_LC_Compressed.rkg")};
    const auto raw{rawData(ghost)};
    assert(std::get<std::uint32_t>(ghost.fileCrc32()) ==
            crc32(ByteSpan{raw}.first(raw.size() - 4)));
    assert(detail::readBigEndian<std::uint32_t>(raw.data() + raw.size() - 4) ==
            std::get<std::uint32_t>(ghost.fileCrc32()));

    const auto headerData{ghost.header().rawData()};
    std::vector<std::uint8_t> buffer{headerData.begin(), headerData.end()};
    const auto inputData{std::get<std::vector<std::uint8_t>>(ghost.inputData().rawData())};
    buffer.insert(buffer.end(), inputData.begin(), inputData.end());
    assert(std::get<std::uint32_t>(ghost.baseCrc32()) == crc32(buffer));

    const auto reparsed{std::get<Ghost>(Ghost::createFromBytes(raw))};
    assert(reparsed.header().finishTime().totalMilliseconds() == 63904);
    assert(reparsed.header().slotId() == SlotId::LuigiCircuit);
    assert(reparsed.header().lapCount() == 3);
    assert(reparsed.inputData().controllerInputs().size() ==
            ghost.inputData().controllerInputs().size());
}

static void testGhostSettings() {
    auto ghost{loadGhost("JC_LC_Compressed.rkg")};
    const auto withFooter{rawData(ghost)};
    ghost.setShouldPreserveExternalFooter(false);
    const auto withoutFooter{rawData(ghost)};
    // The footer is present, so the raw data with it is larger
    assert(withFooter.size() > withoutFooter.size());

    ghost.setShouldPreserveExternalFooter(true);
    assert(ghost.header().isCompressed());
    ghost.setInputDataCompressed(false);
    assert(!ghost.header().isCompressed());
    assert(!ghost.inputData().compressed());
}

static void testShroomstrat() {
    auto ghost{loadGhost("JC_LC_Compressed.rkg")};
    assert(ghost.shroomstrat() == std::get<Shroomstrat>(Shroomstrat::create(1, 1, 1, 3)));
    // Estimated from the input data without the footer
    ghost.setShouldPreserveExternalFooter(false);
    assert(ghost.shroomstrat() == std::get<Shroomstrat>(Shroomstrat::create(1, 1, 1, 3)));

    assert(std::get<Shroomstrat::Error>(Shroomstrat::create(1, 1, 1, 0)) ==
            Shroomstrat::Error::LapCountInvalid);
    assert(std::get<Shroomstrat::Error>(Shroomstrat::create(4, 1, 1, 3)) ==
            Shroomstrat::Error::ShroomUsageInvalid);
    assert(std::get<Shroomstrat>(Shroomstrat::create(3, 0, 1, 3)).toString() == "1-0-1");
}

void testGhost() {
    testFullGhost();
    printFullGhost();
    testWriteToGhost();
    printCurrentWrGhosts();
    testResaves();
    testKenRestoration();
    testGhostErrors();
    testGhostFromFile();
    testNewGhost();
    testGhostCrcs();
    testGhostSettings();
    testShroomstrat();
}
