#include "test_input_data.hpp"
#include "test_helpers.hpp"
#include <cassert>
#include <iostream>
#include <rkg/detail/Bits.hpp>
#include <rkg/input/InputData.hpp>
#include <rkg/input/Yaz1.hpp>
#include <variant>

using namespace rkg;
using namespace rkg::input;
using rkg::header::Controller;

static StickInput stick(const std::uint16_t x, const std::uint16_t y) {
    return std::get<StickInput>(StickInput::create(x, y));
}

static ControllerInput makeInput(const bool accelerator, const bool brake,
        const DriftFlag driftFlag, const std::uint32_t frames,
        const DPadButton dpad = DPadButton::None) {
    return ControllerInput{accelerator, brake, false, driftFlag, false, false, false, dpad,
            stick(7, 7), frames};
}


static void testStickInput() {
    const auto center{stick(7, 7)};
    assert(center.x() == 7);
    assert(center.y() == 7);

    assert(std::holds_alternative<StickInput>(StickInput::create(0, 0)));
    assert(std::holds_alternative<StickInput>(StickInput::create(14, 14)));
    assert(std::get<StickInput::Error>(StickInput::create(15, 7)) ==
            StickInput::Error::InvalidStickInput);
    assert(std::get<StickInput::Error>(StickInput::create(7, 15)) ==
            StickInput::Error::InvalidStickInput);

    const auto decoded{std::get<StickInput>(StickInput::fromByte(stick(5, 9).toByte()))};
    assert(decoded.x() == 5);
    assert(decoded.y() == 9);
    // x is the high nibble, y is the low nibble
    assert(stick(0xA, 0xB).toByte() == 0xAB);
    // 0xFF: x = 15 > 14
    assert(std::holds_alternative<StickInput::Error>(StickInput::fromByte(0xFF)));

    for (const Controller controller : {Controller::WiiWheel, Controller::Nunchuk,
                 Controller::Classic, Controller::GameCube}) {
        assert(!center.isImpossible(controller));
    }

    // {0, 0} is in the first 24 illegal inputs (shared by all non-Wii Wheel controllers)
    const auto corner{stick(0, 0)};
    assert(corner.isImpossible(Controller::Nunchuk));
    assert(corner.isImpossible(Controller::Classic));
    assert(corner.isImpossible(Controller::GameCube));
    assert(!corner.isImpossible(Controller::WiiWheel));

    // {0, 11} is only illegal for GameCube/Classic controllers
    const auto gameCubeOnly{stick(0, 11)};
    assert(!gameCubeOnly.isImpossible(Controller::Nunchuk));
    assert(gameCubeOnly.isImpossible(Controller::Classic));
    assert(gameCubeOnly.isImpossible(Controller::GameCube));
    assert(!gameCubeOnly.isImpossible(Controller::WiiWheel));

    // the Wii Wheel has no illegal stick inputs at all
    assert(!stick(0, 14).isImpossible(Controller::WiiWheel));
}

static void testDPadButton() {
    assert(std::get<DPadButton>(dpadButtonFromByte(0x00)) == DPadButton::None);
    assert(std::get<DPadButton>(dpadButtonFromByte(0x10)) == DPadButton::Up);
    assert(std::get<DPadButton>(dpadButtonFromByte(0x20)) == DPadButton::Down);
    assert(std::get<DPadButton>(dpadButtonFromByte(0x30)) == DPadButton::Left);
    assert(std::get<DPadButton>(dpadButtonFromByte(0x40)) == DPadButton::Right);
    assert(std::get<DPadButton>(dpadButtonFromByte(0x80)) == DPadButton::Unknown);
    // (0x50 & 0x70) >> 4 = 5, which is not a valid direction
    assert(std::holds_alternative<DPadButtonError>(dpadButtonFromByte(0x50)));
}

static void testControllerInput() {
    const ControllerInput controllerInput{true, false, false, DriftFlag::AutoDetect, false, false,
            false, DPadButton::Up, stick(7, 7), 5};
    assert(controllerInput.accelerator());
    assert(!controllerInput.brake());
    assert(!controllerInput.brakeDrift());
    assert(controllerInput.driftFlag() == DriftFlag::AutoDetect);
    assert(!controllerInput.item());
    assert(!controllerInput.unknownFaceButton());
    assert(controllerInput.dpad() == DPadButton::Up);
    assert(controllerInput.stick() == stick(7, 7));
    assert(controllerInput.frameDuration() == 5);

    // the D-Pad and duration don't affect face button equality
    assert(makeInput(true, false, DriftFlag::AutoDetect, 1)
                    .faceButtonsEqualTo(
                            makeInput(true, false, DriftFlag::AutoDetect, 5, DPadButton::Up)));

    const ControllerInput neutral{};
    assert(neutral.driftFlag() == DriftFlag::AutoDetect);
    assert(neutral.frameDuration() == 1);
}

static void testIllegalInputs() {
    assert(std::get<InputData::Error>(InputData::create({}, false)) ==
            InputData::Error::InputDataLengthTooShort);

    auto inputData{std::get<InputData>(
            InputData::create({makeInput(true, false, DriftFlag::AutoDetect, 10),
                                      makeInput(true, true, DriftFlag::AutoDetect, 10),
                                      makeInput(true, false, DriftFlag::AutoDetect, 10)},
                    false))};
    assert(!inputData.containsIllegalBrakeOrDriftInputs());

    inputData = std::get<InputData>(
            InputData::create({makeInput(true, false, DriftFlag::Disabled, 10),
                                      makeInput(true, true, DriftFlag::Enabled, 10),
                                      makeInput(true, false, DriftFlag::Disabled, 10)},
                    false));
    assert(!inputData.containsIllegalBrakeOrDriftInputs());

    inputData = std::get<InputData>(
            InputData::create({makeInput(true, false, DriftFlag::Disabled, 10),
                                      makeInput(true, true, DriftFlag::Disabled, 10),
                                      makeInput(true, false, DriftFlag::Disabled, 10)},
                    false));
    assert(inputData.containsIllegalBrakeOrDriftInputs());

    inputData = std::get<InputData>(
            InputData::create({makeInput(true, false, DriftFlag::Disabled, 10),
                                      makeInput(true, true, DriftFlag::Enabled, 10),
                                      makeInput(true, false, DriftFlag::Enabled, 10)},
                    false));
    assert(inputData.containsIllegalBrakeOrDriftInputs());
}

static void testSingleInput() {
    const auto data{std::get<InputData>(
            InputData::create({makeInput(true, false, DriftFlag::AutoDetect, 100)}, false))};
    assert(data.controllerInputs().size() == 1);
    assert(!data.compressed());
    assert(data.faceButtonInputCount() == 1);
    assert(data.stickInputCount() == 1);
    assert(data.dpadButtonInputCount() == 1);

    // Runs longer than 255 frames are split
    const auto longData{std::get<InputData>(
            InputData::create({makeInput(true, false, DriftFlag::AutoDetect, 600)}, false))};
    assert(longData.faceButtonInputCount() == 3);
    assert(longData.stickInputCount() == 3);
    assert(longData.dpadButtonInputCount() == 1);
    const auto reparsed{std::get<InputData>(
            InputData::createFromBytes(std::get<std::vector<std::uint8_t>>(longData.rawData())))};
    assert(reparsed.controllerInputs() == longData.controllerInputs());

    constexpr std::array<std::uint8_t, 4> kTooShort{};
    assert(std::get<InputData::Error>(InputData::createFromBytes(kTooShort)) ==
            InputData::Error::InputDataLengthTooShort);
}

static void testInputAtFrame() {
    const auto data{std::get<InputData>(
            InputData::create({makeInput(true, false, DriftFlag::AutoDetect, 10)}, false))};
    assert(!data.inputAtFrame(0));
    assert(data.inputAtFrame(1));
    assert(data.inputAtFrame(10));
    assert(!data.inputAtFrame(11));
    assert(data.frameRangeAtIndex(0) == (FrameRange{1, 11}));
    assert(!data.frameRangeAtIndex(1));

    auto compressible{std::get<InputData>(
            InputData::create({makeInput(false, false, DriftFlag::AutoDetect, 50)}, false))};
    assert(!compressible.compressed());
    compressible.setCompressed(true);
    assert(compressible.compressed());
}

static void testInputDataFromFiles() {
    const auto rkgData{readBytes(ghostPath("JC_LC_Compressed.rkg"))};
    const auto inputData{std::get<InputData>(InputData::createFromBytes(
            ByteSpan{rkgData}.subspan(0x88, rkgData.size() - 0xE0 - 0x88)))};
    assert(inputData.faceButtonInputCount() == 0x18);
    assert(inputData.stickInputCount() == 0x037B);
    assert(inputData.dpadButtonInputCount() == 0x09);
    assert(inputData.controllerInputs().size() == 907);
    assert(inputData.compressed());
    assert(!inputData.containsIllegalBrakeOrDriftInputs());

    for (const char *name : {"illegal_drift_input.rkg", "illegal_brake_input.rkg"}) {
        const auto data{readBytes(ghostPath(name))};
        const auto illegal{std::get<InputData>(InputData::createFromBytes(
                ByteSpan{data}.subspan(0x88, data.size() - 0x04 - 0x88)))};
        assert(illegal.containsIllegalBrakeOrDriftInputs());
    }
}

static void testRecompressedInputData() {
    const auto rkgData{readBytes(ghostPath("JC_LC_Compressed.rkg"))};
    const ByteSpan originalData{ByteSpan{rkgData}.subspan(0x88, rkgData.size() - 0xE0 - 0x88)};
    const auto decompressedData{*yaz1Decompress(originalData.subspan(0x04))};
    const auto recompressedData{yaz1Compress(decompressedData)};

    const auto originalInputData{std::get<InputData>(InputData::createFromBytes(originalData))};
    const auto recompressedInputData{
            std::get<InputData>(InputData::createFromBytes(recompressedData))};

    assert(originalData.size() - 12 == detail::readBigEndian<std::uint32_t>(originalData.data()));
    assert(recompressedData.size() - 4 ==
            detail::readBigEndian<std::uint32_t>(recompressedData.data()));
    assert(originalInputData.controllerInputs() == recompressedInputData.controllerInputs());
    assert(originalInputData.controllerInputs().size() > 100);

    for (const auto &compressed : {ctgpCompress(decompressedData), spCompress(decompressedData)}) {
        const auto reparsed{std::get<InputData>(InputData::createFromBytes(compressed))};
        assert(reparsed.controllerInputs() == originalInputData.controllerInputs());
    }
}

static void printInputFunctions() {
    const auto rkgData{readBytes(ghostPath("JC_LC_Compressed.rkg"))};
    const auto inputData{std::get<InputData>(InputData::createFromBytes(
            ByteSpan{rkgData}.subspan(0x88, rkgData.size() - 0xE0 - 0x88)))};

    
    std::cout << "Total frame duration: " << inputData.totalFrameDuration() << " ("
              << static_cast<float>(inputData.totalFrameDuration()) / 59.94F * 1000.0F << " ms)\n";
    const auto index{*inputData.inputIndexAtFrame(259)};
    std::cout << "Input at frame 259: " << inputData.controllerInputs().at(index) << '\n';
    std::cout << "Input at frame 259: " << *inputData.inputAtFrame(259) << '\n';
    std::cout << "Illegal input frames:";
    for (const std::uint32_t frame : inputData.illegalInputFrames()) {
        std::cout << ' ' << frame;
    }
    std::cout << '\n';
    std::cout << "Total A button hold duration: "
              << inputData.totalHoldDuration(&ControllerInput::accelerator) << '\n';
    std::cout << "Total drift duration: " << inputData.totalDriftDuration() << '\n';
    std::cout << "Right nudge count: "
              << inputData.pressCount([](const ControllerInput &controllerInput) {
                     return controllerInput.stick().x() > 7;
                 })
              << '\n';
    std::cout << "Acceleration press count: " << inputData.pressCount(&ControllerInput::accelerator)
              << '\n';
}

void testInputData() {
    testStickInput();
    testDPadButton();
    testControllerInput();
    testIllegalInputs();
    testSingleInput();
    testInputAtFrame();
    testInputDataFromFiles();
    testRecompressedInputData();
    printInputFunctions();
}
