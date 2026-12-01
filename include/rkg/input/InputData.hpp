#ifndef RKG_INPUT_DATA_HPP
#define RKG_INPUT_DATA_HPP

#include <cstdint>
#include <functional>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/input/CompressionMethod.hpp>
#include <rkg/input/ControllerInput.hpp>
#include <variant>
#include <vector>

namespace rkg::input {

/// @brief The frames covered by a controller input, from `start` (inclusive) to `end` (exclusive).
/// The first frame of a race is frame 1
struct FrameRange {
    std::uint32_t start;
    std::uint32_t end;

    [[nodiscard]] constexpr bool contains(const std::uint32_t frame) const {
        return frame >= start && frame < end;
    }

    constexpr bool operator==(const FrameRange &other) const {
        return start == other.start && end == other.end;
    }
    constexpr bool operator!=(const FrameRange &other) const {
        return !(*this == other);
    }
};

/// @brief A ghost's decoded controller input sequence, stored as a list of ControllerInputs, each
/// of which lasts for its frame duration
class InputData {
public:
    enum class Error {
        /// @brief The input data is impossibly short.
        InputDataLengthTooShort,
        /// @brief The decompressed input data is longer than 0x2774 bytes.
        InputDataLengthTooLong,
        /// @brief The input data is malformed.
        InputDataMalformed,
        /// @brief A face button byte does not correspond to any known button.
        FaceButtonInvalid,
        /// @brief A stick input byte has an axis value above 14.
        StickInputInvalid,
        /// @brief A D-Pad byte does not correspond to any known button.
        DPadButtonInvalid,
    };

    /// @brief The size of uncompressed input data in a ghost file
    static constexpr std::size_t kMaxSize{0x2774};

private:
    std::vector<ControllerInput> m_controllerInputs{};
    bool m_compressed{};
    CompressionMethod m_compressionMethod{CompressionMethod::Vanilla};

    InputData(std::vector<ControllerInput> controllerInputs, bool compressed);

public:
    /// @brief Creates input data from a non-empty list of controller inputs.
    ///
    /// Fails if the list is empty, or if its uncompressed raw data would exceed 0x2774 bytes
    [[nodiscard]] static std::variant<InputData, Error> create(
            std::vector<ControllerInput> controllerInputs, bool compressed);

    /// @brief Parses input data from the bytes of an RKG file starting at offset 0x88.
    ///
    /// Yaz1 compressed data (whose "Yaz1" magic starts at offset 4) is decompressed first. Adjacent
    /// entries of the same input are merged
    [[nodiscard]] static std::variant<InputData, Error> createFromBytes(ByteSpan bytes);

    /// @brief Returns the input at the given frame of the race, or std::nullopt if the frame is 0
    /// or past the end of the input data
    [[nodiscard]] std::optional<ControllerInput> inputAtFrame(std::uint32_t frame) const;

    /// @brief Returns the index of the controller input active at the given frame of the race, or
    /// std::nullopt if the frame is 0 or past the end of the input data
    [[nodiscard]] std::optional<std::size_t> inputIndexAtFrame(std::uint32_t frame) const;

    /// @brief Returns the frames covered by the controller input at the given index, or
    /// std::nullopt if the index is out of range
    [[nodiscard]] std::optional<FrameRange> frameRangeAtIndex(std::size_t index) const;

    /// @brief Returns the frames covered by each controller input, in order
    [[nodiscard]] std::vector<FrameRange> frameRanges() const;

    /// @brief Returns the total duration of the input sequence, in frames
    [[nodiscard]] std::uint32_t totalFrameDuration() const;

    /// @brief Returns whether any input is illegal under normal race conditions; see
    /// illegalInputFrames()
    [[nodiscard]] bool containsIllegalBrakeOrDriftInputs() const;

    /// @brief Returns the starting frame of each controller input that is illegal under normal race
    /// conditions.
    ///
    /// Two conditions are checked: a drift flag set without the brake button held, and a brake +
    /// accelerator combination without the drift flag despite the previous input having the
    /// accelerator but no brake (where the game would have set the drift flag automatically)
    [[nodiscard]] std::vector<std::uint32_t> illegalInputFrames() const;

    /// @brief Returns the total number of frames for which `held` returns true.
    ///
    /// For example, `totalHoldDuration(&ControllerInput::accelerator)` returns the number of frames
    /// the accelerator button is held
    template <typename Predicate>
    [[nodiscard]] std::uint32_t totalHoldDuration(Predicate held) const;

    /// @brief Returns the total number of frames drift is effectively active, accounting for
    /// auto-detected drift flags
    [[nodiscard]] std::uint32_t totalDriftDuration() const;

    /// @brief Returns the number of times `held` changes from false to true across the input
    /// sequence (the first input counts as a press if `held` is true for it).
    ///
    /// For example, `pressCount(&ControllerInput::item)` counts item uses
    template <typename Predicate>
    [[nodiscard]] std::uint32_t pressCount(Predicate held) const;

    /// @brief Serializes the input data to the format used in RKG files.
    ///
    /// Compressed input data is Yaz1 compressed with the stored compression method; uncompressed
    /// input data is zero-padded to 0x2774 bytes. Fails if the uncompressed data would exceed
    /// 0x2774 bytes
    [[nodiscard]] std::variant<std::vector<std::uint8_t>, Error> rawData() const;

    /// @brief Serializes the input data like rawData(), but compresses it with the given method
    [[nodiscard]] std::variant<std::vector<std::uint8_t>, Error> rawData(
            CompressionMethod compressionMethod) const;

    /// @brief Returns the byte length of the uncompressed input data (excluding zero padding)
    [[nodiscard]] std::uint16_t decompressedLength() const;

    [[nodiscard]] CompressionMethod compressionMethod() const {
        return m_compressionMethod;
    }
    void setCompressionMethod(const CompressionMethod compressionMethod) {
        m_compressionMethod = compressionMethod;
    }

    /// @brief Returns the number of face button entries rawData() writes (inputs lasting over 255
    /// frames take multiple entries)
    [[nodiscard]] std::uint16_t faceButtonInputCount() const;

    /// @brief Returns the number of stick entries rawData() writes (inputs lasting over 255 frames
    /// take multiple entries)
    [[nodiscard]] std::uint16_t stickInputCount() const;

    /// @brief Returns the number of D-Pad entries rawData() writes (inputs lasting over 4095
    /// frames take multiple entries)
    [[nodiscard]] std::uint16_t dpadButtonInputCount() const;

    [[nodiscard]] const std::vector<ControllerInput> &controllerInputs() const {
        return m_controllerInputs;
    }
    [[nodiscard]] std::vector<ControllerInput> &controllerInputs() {
        return m_controllerInputs;
    }

    /// @brief Returns whether rawData() Yaz1 compresses its output
    [[nodiscard]] bool compressed() const {
        return m_compressed;
    }
    void setCompressed(const bool compressed) {
        m_compressed = compressed;
    }

    bool operator==(const InputData &other) const {
        return m_controllerInputs == other.m_controllerInputs &&
                m_compressed == other.m_compressed &&
                m_compressionMethod == other.m_compressionMethod;
    }
    bool operator!=(const InputData &other) const {
        return !(*this == other);
    }
};

template <typename Predicate>
std::uint32_t InputData::totalHoldDuration(Predicate held) const {
    std::uint32_t total{};
    for (const ControllerInput &input : m_controllerInputs) {
        if (std::invoke(held, input)) {
            total += input.frameDuration();
        }
    }
    return total;
}

template <typename Predicate>
std::uint32_t InputData::pressCount(Predicate held) const {
    std::uint32_t count{};
    for (std::size_t i{}; i < m_controllerInputs.size(); ++i) {
        const bool previouslyHeld{i > 0 && std::invoke(held, m_controllerInputs[i - 1])};
        if (std::invoke(held, m_controllerInputs[i]) && !previouslyHeld) {
            ++count;
        }
    }
    return count;
}

} // namespace rkg::input

#endif // RKG_INPUT_DATA_HPP
