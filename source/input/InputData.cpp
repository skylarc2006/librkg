#include <algorithm>
#include <limits>
#include <rkg/detail/Bits.hpp>
#include <rkg/input/InputData.hpp>
#include <rkg/input/Yaz1.hpp>

namespace rkg::input {

namespace {

constexpr std::size_t kHeaderSize{0x08};
constexpr std::uint32_t kMaxFaceStickFrames{255};
constexpr std::uint32_t kMaxDPadFrames{4095};

/// @brief The face buttons stored in a single face button byte
struct FaceButtons {
    bool accelerator;
    bool brake;
    bool drift;
    bool brakeDrift;
    bool item;
    bool pause;
    bool unknown;

    static FaceButtons fromByte(const std::uint8_t byte) {
        return {(byte & 0x01) != 0, (byte & 0x02) != 0, (byte & 0x08) != 0, (byte & 0x10) != 0,
                (byte & 0x04) != 0, (byte & 0x40) != 0, (byte & 0xA0) != 0};
    }

    static FaceButtons fromInput(const ControllerInput &input, const bool drift) {
        return {input.accelerator(), input.brake(), drift, input.brakeDrift(), input.item(),
                input.pause(), input.unknownFaceButton()};
    }

    [[nodiscard]] std::uint8_t toByte() const {
        return static_cast<std::uint8_t>((accelerator ? 0x01 : 0) | (brake ? 0x02 : 0) |
                (item ? 0x04 : 0) | (drift ? 0x08 : 0) | (brakeDrift ? 0x10 : 0) |
                (unknown ? 0x20 : 0) | (pause ? 0x40 : 0));
    }

    bool operator==(const FaceButtons &other) const {
        return accelerator == other.accelerator && brake == other.brake && drift == other.drift &&
                brakeDrift == other.brakeDrift && item == other.item && pause == other.pause &&
                unknown == other.unknown;
    }
};

/// @brief A face button, stick, or DPad input held for a number of frames
template <typename T>
struct HeldInput {
    T value;
    std::uint32_t frames;
};

/// @brief Merges adjacent inputs of the same value, as a held input spans multiple entries
template <typename T>
void mergeAdjacentInputs(std::vector<HeldInput<T>> &inputs) {
    for (std::size_t i{inputs.size() > 0 ? inputs.size() - 1 : 0}; i-- > 0;) {
        if (inputs[i].value == inputs[i + 1].value) {
            inputs[i].frames += inputs[i + 1].frames;
            inputs.erase(inputs.begin() + static_cast<std::ptrdiff_t>(i) + 1);
        }
    }
}

/// @brief Simulates the drift flag the game sets automatically when the brake is pressed while
/// accelerating, and returns whether `input` has it
bool simulateDrift(bool &simulated, const std::vector<ControllerInput> &inputs,
        const std::size_t index) {
    const bool accelerator{inputs[index].accelerator()};
    const bool brake{inputs[index].brake()};
    const bool previousAccelerator{index > 0 && inputs[index - 1].accelerator()};
    const bool previousBrake{index > 0 && inputs[index - 1].brake()};

    if (!brake) {
        simulated = false;
    } else if ((previousAccelerator || accelerator) && !previousBrake && brake) {
        simulated = true;
    } else if (accelerator && !previousAccelerator && previousBrake) {
        simulated = false;
    }
    return simulated;
}

/// @brief Returns whether the drift flag is effectively set for each input
std::vector<bool> effectiveDriftFlags(const std::vector<ControllerInput> &inputs) {
    std::vector<bool> result;
    result.reserve(inputs.size());
    bool simulated{};
    for (std::size_t i{}; i < inputs.size(); ++i) {
        simulateDrift(simulated, inputs, i);
        switch (inputs[i].driftFlag()) {
        case DriftFlag::Enabled:
            result.push_back(true);
            break;
        case DriftFlag::Disabled:
            result.push_back(false);
            break;
        case DriftFlag::AutoDetect:
            result.push_back(simulated);
            break;
        }
    }
    return result;
}

/// @brief Replaces explicit drift flags with DriftFlag::AutoDetect wherever the game would set the
/// same flag automatically
void assignAutoDetectDriftFlags(std::vector<ControllerInput> &inputs) {
    bool simulated{};
    for (std::size_t i{}; i < inputs.size(); ++i) {
        simulateDrift(simulated, inputs, i);
        if (inputs[i].driftFlag() == DriftFlag::AutoDetect) {
            continue;
        }
        const bool rawDrift{inputs[i].driftFlag() == DriftFlag::Enabled};
        if (rawDrift == simulated) {
            inputs[i].setDriftFlag(DriftFlag::AutoDetect);
        }
    }
}

constexpr std::uint32_t divideCeil(const std::uint32_t value, const std::uint32_t divisor) {
    return value / divisor + (value % divisor != 0 ? 1 : 0);
}


template <typename Equal>
std::uint16_t entryCount(const std::vector<ControllerInput> &inputs, Equal equal,
        const std::uint32_t maxFrames) {
    std::uint32_t currentFrames{};
    std::uint16_t count{};
    for (std::size_t i{}; i < inputs.size(); ++i) {
        if (i == 0 || equal(inputs[i], inputs[i - 1])) {
            currentFrames += inputs[i].frameDuration();
        } else {
            count = static_cast<std::uint16_t>(count + divideCeil(currentFrames, maxFrames));
            currentFrames = inputs[i].frameDuration();
        }
    }
    return static_cast<std::uint16_t>(count + divideCeil(currentFrames, maxFrames));
}

void appendBigEndian(std::vector<std::uint8_t> &data, const std::uint16_t value) {
    data.push_back(static_cast<std::uint8_t>(value >> 8));
    data.push_back(static_cast<std::uint8_t>(value & 0xFF));
}

/// @brief Appends a run of a face button or stick byte, split into entries of at most 255 frames
void appendByteRun(std::vector<std::uint8_t> &data, const std::uint8_t byte,
        const std::uint32_t frames) {
    for (std::uint32_t i{}; i < frames / kMaxFaceStickFrames; ++i) {
        data.push_back(byte);
        data.push_back(static_cast<std::uint8_t>(kMaxFaceStickFrames));
    }
    if (frames % kMaxFaceStickFrames != 0) {
        data.push_back(byte);
        data.push_back(static_cast<std::uint8_t>(frames % kMaxFaceStickFrames));
    }
}

} // namespace

InputData::InputData(std::vector<ControllerInput> controllerInputs, const bool compressed)
    : m_controllerInputs{std::move(controllerInputs)}, m_compressed{compressed} {}

std::variant<InputData, InputData::Error> InputData::create(
        std::vector<ControllerInput> controllerInputs, const bool compressed) {
    if (controllerInputs.empty()) {
        return Error::InputDataLengthTooShort;
    }

    InputData inputData{std::move(controllerInputs), false};
    const auto rawData{inputData.rawData()};
    if (std::holds_alternative<Error>(rawData)) {
        return std::get<Error>(rawData);
    }
    inputData.setCompressed(compressed);

    return inputData;
}

std::variant<InputData, InputData::Error> InputData::createFromBytes(const ByteSpan bytes) {
    if (bytes.size() < kHeaderSize) {
        return Error::InputDataLengthTooShort;
    }

    bool compressed{};
    std::vector<std::uint8_t> data;
    if (bytes.subspan(4, 4).equals(magic("Yaz1"))) {
        compressed = true;
        if (bytes.size() >= 0x10 &&
                detail::readBigEndian<std::uint32_t>(bytes.data() + 0x08) > kMaxSize) {
            return Error::InputDataLengthTooLong;
        }
        auto decompressed{yaz1Decompress(bytes.subspan(4))};
        if (!decompressed) {
            return Error::InputDataMalformed;
        }
        data = std::move(*decompressed);
    } else {
        data = bytes.toVector();
    }

    if (data.size() > kMaxSize) {
        return Error::InputDataLengthTooLong;
    }

    const std::size_t faceButtonInputCount{detail::readBigEndian<std::uint16_t>(data.data())};
    const std::size_t stickInputCount{detail::readBigEndian<std::uint16_t>(data.data() + 0x02)};
    const std::size_t dpadButtonInputCount{
            detail::readBigEndian<std::uint16_t>(data.data() + 0x04)};
    // bytes 0x06-0x07: padding

    const std::size_t entryCount{faceButtonInputCount + stickInputCount + dpadButtonInputCount};
    if (data.size() < entryCount * 2 + kHeaderSize) {
        return Error::InputDataMalformed;
    }

    const std::uint8_t *entry{data.data() + kHeaderSize};

    std::vector<HeldInput<FaceButtons>> faceButtonInputs;
    faceButtonInputs.reserve(faceButtonInputCount);
    for (std::size_t i{}; i < faceButtonInputCount; ++i, entry += 2) {
        faceButtonInputs.push_back({FaceButtons::fromByte(entry[0]), entry[1]});
    }

    std::vector<HeldInput<StickInput>> stickInputs;
    stickInputs.reserve(stickInputCount);
    for (std::size_t i{}; i < stickInputCount; ++i, entry += 2) {
        const auto stickInput{StickInput::fromByte(entry[0])};
        if (std::holds_alternative<StickInput::Error>(stickInput)) {
            return Error::StickInputInvalid;
        }
        stickInputs.push_back({std::get<StickInput>(stickInput), entry[1]});
    }

    std::vector<HeldInput<DPadButton>> dpadButtonInputs;
    dpadButtonInputs.reserve(dpadButtonInputCount);
    for (std::size_t i{}; i < dpadButtonInputCount; ++i, entry += 2) {
        const auto dpadButton{dpadButtonFromByte(entry[0])};
        if (std::holds_alternative<DPadButtonError>(dpadButton)) {
            return Error::DPadButtonInvalid;
        }
        const auto frames{
                static_cast<std::uint32_t>(detail::readBigEndian<std::uint16_t>(entry) & 0xFFF)};
        dpadButtonInputs.push_back({std::get<DPadButton>(dpadButton), frames});
    }

    // Combine adjacent entries when the same input is held across multiple entries
    mergeAdjacentInputs(faceButtonInputs);
    mergeAdjacentInputs(stickInputs);
    mergeAdjacentInputs(dpadButtonInputs);

    std::vector<ControllerInput> controllerInputs;

    // Current position in each input stream
    std::size_t faceIndex{};
    std::size_t stickIndex{};
    std::size_t dpadIndex{};

    // Frames consumed from the current entry of each stream
    std::uint32_t faceOffset{};
    std::uint32_t stickOffset{};
    std::uint32_t dpadOffset{};

    constexpr std::uint32_t kExhausted{std::numeric_limits<std::uint32_t>::max()};

    // Continue until all streams are exhausted
    while (faceIndex < faceButtonInputs.size() || stickIndex < stickInputs.size() ||
            dpadIndex < dpadButtonInputs.size()) {
        const HeldInput<FaceButtons> *face{
                faceIndex < faceButtonInputs.size() ? &faceButtonInputs[faceIndex] : nullptr};
        const HeldInput<StickInput> *stick{
                stickIndex < stickInputs.size() ? &stickInputs[stickIndex] : nullptr};
        const HeldInput<DPadButton> *dpad{
                dpadIndex < dpadButtonInputs.size() ? &dpadButtonInputs[dpadIndex] : nullptr};

        // Frames remaining for the current entry of each stream
        const std::uint32_t faceRemaining{face ? face->frames - faceOffset : kExhausted};
        const std::uint32_t stickRemaining{stick ? stick->frames - stickOffset : kExhausted};
        const std::uint32_t dpadRemaining{dpad ? dpad->frames - dpadOffset : kExhausted};

        // The next input change happens when the first stream's entry ends
        const std::uint32_t duration{std::min({faceRemaining, stickRemaining, dpadRemaining})};
        if (duration == kExhausted) {
            break;
        }

        const FaceButtons faceButtons{face ? face->value : FaceButtons{}};
        controllerInputs.emplace_back(faceButtons.accelerator, faceButtons.brake,
                faceButtons.brakeDrift,
                faceButtons.drift ? DriftFlag::Enabled : DriftFlag::Disabled, faceButtons.item,
                faceButtons.pause, faceButtons.unknown, dpad ? dpad->value : DPadButton::None,
                stick ? stick->value : StickInput{}, duration);

        faceOffset += duration;
        stickOffset += duration;
        dpadOffset += duration;

        if (face && faceOffset >= face->frames) {
            ++faceIndex;
            faceOffset = 0;
        }
        if (stick && stickOffset >= stick->frames) {
            ++stickIndex;
            stickOffset = 0;
        }
        if (dpad && dpadOffset >= dpad->frames) {
            ++dpadIndex;
            dpadOffset = 0;
        }
    }

    assignAutoDetectDriftFlags(controllerInputs);

    return InputData{std::move(controllerInputs), compressed};
}

std::optional<ControllerInput> InputData::inputAtFrame(const std::uint32_t frame) const {
    const auto index{inputIndexAtFrame(frame)};
    if (!index) {
        return std::nullopt;
    }
    return m_controllerInputs[*index];
}

std::optional<std::size_t> InputData::inputIndexAtFrame(const std::uint32_t frame) const {
    if (frame == 0) {
        return std::nullopt;
    }
    const auto ranges{frameRanges()};
    for (std::size_t i{}; i < ranges.size(); ++i) {
        if (ranges[i].contains(frame)) {
            return i;
        }
    }
    return std::nullopt;
}

std::optional<FrameRange> InputData::frameRangeAtIndex(const std::size_t index) const {
    if (index >= m_controllerInputs.size()) {
        return std::nullopt;
    }
    return frameRanges()[index];
}

std::vector<FrameRange> InputData::frameRanges() const {
    std::vector<FrameRange> ranges;
    ranges.reserve(m_controllerInputs.size());
    std::uint32_t elapsed{};
    for (const ControllerInput &input : m_controllerInputs) {
        const std::uint32_t start{elapsed + 1};
        elapsed += input.frameDuration();
        ranges.push_back({start, elapsed + 1});
    }
    return ranges;
}

std::uint32_t InputData::totalFrameDuration() const {
    std::uint32_t total{};
    for (const ControllerInput &input : m_controllerInputs) {
        total += input.frameDuration();
    }
    return total;
}

bool InputData::containsIllegalBrakeOrDriftInputs() const {
    return !illegalInputFrames().empty();
}

std::vector<std::uint32_t> InputData::illegalInputFrames() const {
    const auto effectiveDrifts{effectiveDriftFlags(m_controllerInputs)};
    const auto ranges{frameRanges()};
    std::vector<std::uint32_t> illegalFrames;

    for (std::size_t i{}; i < m_controllerInputs.size(); ++i) {
        const ControllerInput &input{m_controllerInputs[i]};
        bool illegal{};
        if (effectiveDrifts[i] && !input.brake()) {
            // Illegal drift input
            illegal = true;
        } else if (i > 0) {
            const ControllerInput &previousInput{m_controllerInputs[i - 1]};
            // Illegal brake input (the drift flag isn't set when it should be)
            illegal = input.brake() && input.accelerator() && !effectiveDrifts[i] &&
                    previousInput.accelerator() && !previousInput.brake();
        }

        if (illegal) {
            illegalFrames.push_back(ranges[i].start);
        }
    }

    return illegalFrames;
}

std::uint32_t InputData::totalDriftDuration() const {
    const auto effectiveDrifts{effectiveDriftFlags(m_controllerInputs)};
    std::uint32_t total{};
    for (std::size_t i{}; i < m_controllerInputs.size(); ++i) {
        if (effectiveDrifts[i]) {
            total += m_controllerInputs[i].frameDuration();
        }
    }
    return total;
}

std::variant<std::vector<std::uint8_t>, InputData::Error> InputData::rawData() const {
    return rawData(m_compressionMethod);
}

std::variant<std::vector<std::uint8_t>, InputData::Error> InputData::rawData(
        const CompressionMethod compressionMethod) const {
    std::vector<std::uint8_t> data;

    // Input data header
    appendBigEndian(data, faceButtonInputCount());
    appendBigEndian(data, stickInputCount());
    appendBigEndian(data, dpadButtonInputCount());
    appendBigEndian(data, 0);

    const std::vector<ControllerInput> &inputs{m_controllerInputs};

    // Face button array
    const auto effectiveDrifts{effectiveDriftFlags(inputs)};
    std::vector<HeldInput<FaceButtons>> faceButtonInputs;
    for (std::size_t i{}; i < inputs.size(); ++i) {
        if (i > 0 && inputs[i].faceButtonsEqualTo(inputs[i - 1])) {
            faceButtonInputs.back().frames += inputs[i].frameDuration();
        } else {
            faceButtonInputs.push_back({FaceButtons::fromInput(inputs[i], effectiveDrifts[i]),
                    inputs[i].frameDuration()});
        }
    }
    for (const auto &[faceButtons, frames] : faceButtonInputs) {
        appendByteRun(data, faceButtons.toByte(), frames);
    }

    // Stick input array
    std::vector<HeldInput<StickInput>> stickInputs;
    for (std::size_t i{}; i < inputs.size(); ++i) {
        if (i > 0 && inputs[i].stick() == inputs[i - 1].stick()) {
            stickInputs.back().frames += inputs[i].frameDuration();
        } else {
            stickInputs.push_back({inputs[i].stick(), inputs[i].frameDuration()});
        }
    }
    for (const auto &[stickInput, frames] : stickInputs) {
        appendByteRun(data, stickInput.toByte(), frames);
    }

    // DPad input array
    std::vector<HeldInput<DPadButton>> dpadButtonInputs;
    for (std::size_t i{}; i < inputs.size(); ++i) {
        if (i > 0 && inputs[i].dpad() == inputs[i - 1].dpad()) {
            dpadButtonInputs.back().frames += inputs[i].frameDuration();
        } else {
            dpadButtonInputs.push_back({inputs[i].dpad(), inputs[i].frameDuration()});
        }
    }
    for (const auto &[dpadButton, frames] : dpadButtonInputs) {
        const auto nibble{static_cast<std::uint16_t>(toNibble(dpadButton) << 12)};
        for (std::uint32_t i{}; i < frames / kMaxDPadFrames; ++i) {
            appendBigEndian(data, static_cast<std::uint16_t>(nibble | kMaxDPadFrames));
        }
        if (frames % kMaxDPadFrames != 0) {
            appendBigEndian(data, static_cast<std::uint16_t>(nibble | (frames % kMaxDPadFrames)));
        }
    }

    if (data.size() > kMaxSize) {
        return Error::InputDataLengthTooLong;
    }

    if (!m_compressed) {
        data.resize(kMaxSize, 0);
        return data;
    }

    switch (compressionMethod) {
    case CompressionMethod::CTGP:
        return ctgpCompress(data);
    case CompressionMethod::SP:
        return spCompress(data);
    case CompressionMethod::Vanilla:
        break;
    }
    return yaz1Compress(data);
}

std::uint16_t InputData::decompressedLength() const {
    const std::uint32_t entries{static_cast<std::uint32_t>(faceButtonInputCount()) +
            stickInputCount() + dpadButtonInputCount()};
    const std::uint32_t length{static_cast<std::uint32_t>(kHeaderSize) + entries * 2};
    return length > std::numeric_limits<std::uint16_t>::max() ?
            std::numeric_limits<std::uint16_t>::max() :
            static_cast<std::uint16_t>(length);
}

std::uint16_t InputData::faceButtonInputCount() const {
    return entryCount(
            m_controllerInputs,
            [](const ControllerInput &lhs, const ControllerInput &rhs) {
                return lhs.faceButtonsEqualTo(rhs);
            },
            kMaxFaceStickFrames);
}

std::uint16_t InputData::stickInputCount() const {
    return entryCount(
            m_controllerInputs,
            [](const ControllerInput &lhs, const ControllerInput &rhs) {
                return lhs.stick() == rhs.stick();
            },
            kMaxFaceStickFrames);
}

std::uint16_t InputData::dpadButtonInputCount() const {
    return entryCount(
            m_controllerInputs,
            [](const ControllerInput &lhs, const ControllerInput &rhs) {
                return lhs.dpad() == rhs.dpad();
            },
            kMaxDPadFrames);
}

} // namespace rkg::input
