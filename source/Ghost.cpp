#include <cmath>
#include <rkg/Crc.hpp>
#include <rkg/Ghost.hpp>
#include <rkg/detail/Bits.hpp>
#include <rkg/detail/File.hpp>
#include <rkg/detail/Sha1.hpp>

namespace rkg {

namespace {

constexpr std::size_t kMinimumSize{0x90};
constexpr std::size_t kInputDataOffset{header::Header::kSize};
constexpr std::size_t kCrc32Size{0x04};

void appendCrc32(std::vector<std::uint8_t> &data) {
    std::array<std::uint8_t, kCrc32Size> crc{};
    detail::writeBigEndian(crc.data(), crc32(data));
    data.insert(data.end(), crc.begin(), crc.end());
}

} // namespace

Ghost::Ghost(header::Header header, input::InputData inputData,
        std::optional<footer::FooterType> footer)
    : m_header{std::move(header)}, m_inputData{std::move(inputData)}, m_footer{std::move(footer)},
      m_shouldPreserveExternalFooter{true} {}

Ghost::Ghost(header::Header header, input::InputData inputData)
    : m_header{std::move(header)}, m_inputData{std::move(inputData)} {
    m_header.setCompressed(m_inputData.compressed());
    m_header.setDecompressedInputDataLength(m_inputData.decompressedLength());
}

std::variant<Ghost, Ghost::Error> Ghost::createFromFile(const std::filesystem::path &path) {
    const auto data{detail::readFile(path)};
    if (!data) {
        return ErrorKind::IOError;
    }
    return createFromBytes(*data);
}

std::variant<Ghost, Ghost::Error> Ghost::createFromBytes(const ByteSpan bytes) {
    if (bytes.size() < kMinimumSize) {
        return ErrorKind::DataLengthTooShort;
    }

    auto header{header::Header::createFromBytes(bytes.first(header::Header::kSize))};
    if (std::holds_alternative<header::Header::Error>(header)) {
        return std::get<header::Header::Error>(header);
    }

    std::size_t inputDataLength{};
    if (bytes.subspan(0x8C, 4).equals(magic("Yaz1"))) {
        inputDataLength = static_cast<std::size_t>(
                                  detail::readBigEndian<std::uint32_t>(bytes.data() + 0x88)) +
                0x04;
    } else {
        inputDataLength = std::get<header::Header>(header).decompressedInputDataLength();
    }

    if (bytes.size() < kInputDataOffset + inputDataLength + kCrc32Size) {
        return ErrorKind::DataLengthTooShort;
    }

    auto inputData{
            input::InputData::createFromBytes(bytes.subspan(kInputDataOffset, inputDataLength))};
    if (std::holds_alternative<input::InputData::Error>(inputData)) {
        return std::get<input::InputData::Error>(inputData);
    }

    std::optional<footer::FooterType> footer{};
    auto &parsedInputData{std::get<input::InputData>(inputData)};
    if (auto ctgpFooter{footer::ctgp::CTGPFooter::createFromBytes(bytes)};
            std::holds_alternative<footer::ctgp::CTGPFooter>(ctgpFooter)) {
        parsedInputData.setCompressionMethod(input::CompressionMethod::CTGP);
        footer = std::move(std::get<footer::ctgp::CTGPFooter>(ctgpFooter));
    } else if (auto spFooter{footer::sp::SPFooter::createFromBytes(bytes)};
            std::holds_alternative<footer::sp::SPFooter>(spFooter)) {
        parsedInputData.setCompressionMethod(input::CompressionMethod::SP);
        footer = std::move(std::get<footer::sp::SPFooter>(spFooter));
    } else {
        std::size_t sectionLength{inputDataLength};
        if (!parsedInputData.compressed() &&
                bytes.size() >= kInputDataOffset + input::InputData::kMaxSize + kCrc32Size) {
            sectionLength = input::InputData::kMaxSize;
        }
        const std::size_t footerStart{kInputDataOffset + sectionLength + kCrc32Size};
        const std::size_t footerEnd{bytes.size() - kCrc32Size};
        if (footerStart < footerEnd) {
            footer = footer::FooterType{
                    bytes.subspan(footerStart, footerEnd - footerStart).toVector()};
        }
    }

    return Ghost{std::move(std::get<header::Header>(header)), std::move(parsedInputData),
            std::move(footer)};
}

std::variant<std::monostate, Ghost::Error> Ghost::updateGhostSha1() {
    const auto data{rawData()};
    if (std::holds_alternative<Error>(data)) {
        return std::get<Error>(data);
    }

    const auto sha1{detail::computeSha1(std::get<std::vector<std::uint8_t>>(data))};
    if (m_footer) {
        if (auto *ctgpFooter{m_footer->ctgpFooter()}) {
            ctgpFooter->setGhostSha1(sha1);
        }
    }
    return {};
}

std::variant<std::monostate, Ghost::Error> Ghost::saveToFile(const std::filesystem::path &path) {
    const auto updated{updateGhostSha1()};
    if (std::holds_alternative<Error>(updated)) {
        return updated;
    }

    const auto data{rawData()};
    if (std::holds_alternative<Error>(data)) {
        return std::get<Error>(data);
    }

    if (!detail::writeFile(path, std::get<std::vector<std::uint8_t>>(data))) {
        return ErrorKind::IOError;
    }
    return {};
}

void Ghost::setInputDataCompressed(const bool compressed) {
    m_inputData.setCompressed(compressed);
    m_header.setCompressed(compressed);
}

std::variant<std::vector<std::uint8_t>, Ghost::Error> Ghost::rawData() {
    m_inputData.setCompressionMethod(effectiveCompressionMethod());

    auto bytes{headerAndInputBytes()};
    if (std::holds_alternative<Error>(bytes)) {
        return bytes;
    }
    auto &data{std::get<std::vector<std::uint8_t>>(bytes)};

    m_header.setCompressed(m_inputData.compressed());
    m_header.setDecompressedInputDataLength(m_inputData.decompressedLength());

    appendCrc32(data);

    if (m_shouldPreserveExternalFooter && m_footer) {
        const auto footerData{m_footer->rawData()};
        data.insert(data.end(), footerData.begin(), footerData.end());
        appendCrc32(data);
    }

    return bytes;
}

input::CompressionMethod Ghost::effectiveCompressionMethod() const {
    if (m_shouldPreserveExternalFooter && m_footer) {
        if (m_footer->isCtgp()) {
            return input::CompressionMethod::CTGP;
        }
        if (m_footer->isSp()) {
            return input::CompressionMethod::SP;
        }
    }
    return input::CompressionMethod::Vanilla;
}

std::variant<std::vector<std::uint8_t>, Ghost::Error> Ghost::headerAndInputBytes() const {
    const auto inputBytes{m_inputData.rawData(effectiveCompressionMethod())};
    if (std::holds_alternative<input::InputData::Error>(inputBytes)) {
        return std::get<input::InputData::Error>(inputBytes);
    }

    const auto headerBytes{
            m_header.rawData(m_inputData.compressed(), m_inputData.decompressedLength())};
    std::vector<std::uint8_t> data{headerBytes.begin(), headerBytes.end()};
    const auto &input{std::get<std::vector<std::uint8_t>>(inputBytes)};
    data.insert(data.end(), input.begin(), input.end());
    return data;
}

Shroomstrat Ghost::shroomstrat() const {
    if (m_shouldPreserveExternalFooter && m_footer) {
        if (const auto *ctgpFooter{m_footer->ctgpFooter()}) {
            return ctgpFooter->shroomstrat();
        }
        if (const auto *spFooter{m_footer->spFooter()}) {
            if (spFooter->footerVersion() >= 1) {
                return *spFooter->shroomstrat();
            }
        }
    }

    constexpr double kMillisecondsPerFrame{1000.0 / 59.94};
    constexpr std::uint32_t kCountdownFrames{240};
    const std::uint16_t lapCount{m_header.lapCount()};

    std::size_t currentShroomIndex{};
    std::array<std::uint16_t, 3> shroomUsages{};
    std::uint32_t currentFrames{};
    input::ControllerInput previousInput{};

    std::vector<std::uint32_t> lapSplitsMilliseconds;
    for (const header::InGameTime &lap : m_header.lapSplitTimes()) {
        lapSplitsMilliseconds.push_back(lap.totalMilliseconds());
    }

    for (const input::ControllerInput &input : m_inputData.controllerInputs()) {
        if (currentFrames >= kCountdownFrames && currentShroomIndex < shroomUsages.size() &&
                input.item() && !previousInput.item()) {
            const auto currentMilliseconds{
                    detail::integerCast<std::uint32_t>(std::floor(kMillisecondsPerFrame *
                            static_cast<double>(currentFrames - kCountdownFrames)))};

            std::uint16_t currentLap{1};
            std::uint32_t previousLapsMilliseconds{};
            for (const std::uint32_t lapSplit : lapSplitsMilliseconds) {
                if (currentMilliseconds < previousLapsMilliseconds + lapSplit) {
                    break;
                }
                previousLapsMilliseconds += lapSplit;
                ++currentLap;
            }

            if (currentLap <= lapCount) {
                shroomUsages[currentShroomIndex++] = currentLap;
            }
        }

        currentFrames += input.frameDuration();
        previousInput = input;
    }

    const auto shroomstrat{
            Shroomstrat::create(shroomUsages[0], shroomUsages[1], shroomUsages[2], lapCount)};
    if (std::holds_alternative<Shroomstrat::Error>(shroomstrat)) {
        return Shroomstrat::unused(lapCount);
    }
    return std::get<Shroomstrat>(shroomstrat);
}

std::variant<std::uint32_t, Ghost::Error> Ghost::baseCrc32() const {
    const auto bytes{headerAndInputBytes()};
    if (std::holds_alternative<Error>(bytes)) {
        return std::get<Error>(bytes);
    }
    return crc32(std::get<std::vector<std::uint8_t>>(bytes));
}

std::variant<std::uint32_t, Ghost::Error> Ghost::fileCrc32() {
    const auto bytes{rawData()};
    if (std::holds_alternative<Error>(bytes)) {
        return std::get<Error>(bytes);
    }
    const auto &data{std::get<std::vector<std::uint8_t>>(bytes)};
    return crc32(ByteSpan{data}.first(data.size() - kCrc32Size));
}

} // namespace rkg
