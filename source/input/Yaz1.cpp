#include <algorithm>
#include <array>
#include <rkg/detail/Bits.hpp>
#include <rkg/input/InputData.hpp>
#include <rkg/input/Yaz1.hpp>

namespace rkg::input {

namespace {

constexpr std::size_t kHeaderSize{0x10};
constexpr std::size_t kMaxReferenceDistance{0x1000};
constexpr std::size_t kMaxReferenceSize{0x111};

/// @brief Decompresses a single Yaz1 block, or returns std::nullopt if it is truncated or refers
/// to data before its start
std::optional<std::vector<std::uint8_t>> decompressBlock(const ByteSpan source,
        std::size_t sourcePosition, const std::size_t uncompressedSize) {
    std::vector<std::uint8_t> destination;
    destination.reserve(uncompressedSize);

    unsigned int validBitCount{}; // number of valid bits left in the code byte
    std::uint8_t currentCodeByte{};

    while (destination.size() < uncompressedSize) {
        // Read a new code byte if the current one is used up
        if (validBitCount == 0) {
            if (sourcePosition >= source.size()) {
                return std::nullopt;
            }
            currentCodeByte = source[sourcePosition++];
            validBitCount = 8;
        }

        if ((currentCodeByte & 0x80) != 0) {
            // Straight copy
            if (sourcePosition >= source.size()) {
                return std::nullopt;
            }
            destination.push_back(source[sourcePosition++]);
        } else {
            // Back reference
            if (sourcePosition + 1 >= source.size()) {
                return std::nullopt;
            }

            const std::uint8_t byte1{source[sourcePosition++]};
            const std::uint8_t byte2{source[sourcePosition++]};

            const std::size_t distance{(static_cast<std::size_t>(byte1 & 0x0F) << 8) | byte2};
            if (destination.size() < distance + 1) {
                return std::nullopt;
            }
            const std::size_t copySource{destination.size() - (distance + 1)};

            std::size_t byteCount{static_cast<std::size_t>(byte1 >> 4)};
            if (byteCount == 0) {
                if (sourcePosition >= source.size()) {
                    return std::nullopt;
                }
                byteCount = static_cast<std::size_t>(source[sourcePosition++]) + 0x12;
            } else {
                byteCount += 2;
            }

            // The copy may overlap the bytes it writes
            for (std::size_t i{}; i < byteCount; ++i) {
                if (copySource + i >= destination.size()) {
                    return std::nullopt;
                }
                destination.push_back(destination[copySource + i]);
            }
        }

        // Use the next bit of the code byte
        currentCodeByte = static_cast<std::uint8_t>(currentCodeByte << 1);
        --validBitCount;
    }

    return destination;
}

ByteSpan withoutTrailingZeroes(const ByteSpan data) {
    std::size_t size{data.size()};
    while (size > 0 && data[size - 1] == 0) {
        --size;
    }
    return data.first(size);
}

/// @brief Pads compressed data to a multiple of 4 bytes and prepends the Yaz1 headers
std::vector<std::uint8_t> wrapCompressed(std::vector<std::uint8_t> compressed,
        const std::size_t uncompressedSize) {
    compressed.resize((compressed.size() + 3) / 4 * 4, 0);

    std::vector<std::uint8_t> result(4 + kHeaderSize);
    // size of the Yaz1 section (magic + uncompressed size + padding + compressed data)
    detail::writeBigEndian(result.data(),
            static_cast<std::uint32_t>(compressed.size() + kHeaderSize));
    const auto yaz1{magic("Yaz1")};
    std::copy(yaz1.begin(), yaz1.end(), result.begin() + 4);
    detail::writeBigEndian(result.data() + 8, static_cast<std::uint32_t>(uncompressedSize));
    result.insert(result.end(), compressed.begin(), compressed.end());
    return result;
}

struct Match {
    std::size_t size;
    std::size_t position;
};

Match simpleEncode(const ByteSpan source, const std::size_t position) {
    const std::size_t startPosition{
            position > kMaxReferenceDistance ? position - kMaxReferenceDistance : 0};
    const std::size_t maxMatch{source.size() - position};
    Match best{1, 0};

    for (std::size_t i{startPosition}; i < position; ++i) {
        std::size_t j{};
        while (j < maxMatch && source[i + j] == source[j + position]) {
            ++j;
        }
        if (j > best.size) {
            best = {j, i};
        }
    }

    return best;
}

/// @brief Nintendo's encoder state, which looks one byte ahead for a better match.
class NintendoEncoder {
    bool m_previousFlag{};
    Match m_storedMatch{};

public:
    Match encode(const ByteSpan source, const std::size_t position) {
        if (m_previousFlag) {
            m_previousFlag = false;
            return m_storedMatch;
        }

        Match match{simpleEncode(source, position)};

        if (match.size >= 3) {
            m_storedMatch = simpleEncode(source, position + 1);
            if (m_storedMatch.size >= match.size + 2) {
                match.size = 1;
                m_previousFlag = true;
            }
        }

        return match;
    }
};

std::vector<std::uint8_t> encodeYaz1(const ByteSpan source) {
    NintendoEncoder encoder;
    std::array<std::uint8_t, 24> group{}; // 8 codes * 3 bytes maximum
    std::size_t groupSize{};
    std::size_t sourcePosition{};
    unsigned int validBitCount{};
    std::uint8_t currentCodeByte{};
    std::vector<std::uint8_t> output;

    while (sourcePosition < source.size()) {
        const Match match{encoder.encode(source, sourcePosition)};

        if (match.size < 3) {
            group[groupSize++] = source[sourcePosition++];
            currentCodeByte = static_cast<std::uint8_t>(currentCodeByte | (0x80U >> validBitCount));
        } else {
            const std::size_t distance{sourcePosition - match.position - 1};
            std::size_t byteCount{match.size};

            if (byteCount >= 0x12) {
                group[groupSize++] = static_cast<std::uint8_t>(distance >> 8);
                group[groupSize++] = static_cast<std::uint8_t>(distance & 0xFF);
                byteCount = std::min<std::size_t>(byteCount, 0xFF + 0x12);
                group[groupSize++] = static_cast<std::uint8_t>(byteCount - 0x12);
            } else {
                group[groupSize++] =
                        static_cast<std::uint8_t>(((byteCount - 2) << 4) | (distance >> 8));
                group[groupSize++] = static_cast<std::uint8_t>(distance & 0xFF);
            }
            sourcePosition += byteCount;
        }

        if (++validBitCount == 8) {
            output.push_back(currentCodeByte);
            output.insert(output.end(), group.begin(),
                    group.begin() + static_cast<std::ptrdiff_t>(groupSize));
            currentCodeByte = 0;
            validBitCount = 0;
            groupSize = 0;
        }
    }

    if (validBitCount > 0) {
        output.push_back(currentCodeByte);
        output.insert(output.end(), group.begin(),
                group.begin() + static_cast<std::ptrdiff_t>(groupSize));
    }

    return output;
}

/// @brief MKW-SP's `Yaz_encode`, without the destination bound checks
std::vector<std::uint8_t> encodeYaz1Greedy(const ByteSpan source) {
    const std::size_t sourceSize{source.size()};
    std::vector<std::uint8_t> destination;
    destination.reserve(sourceSize);

    std::size_t sourceOffset{};
    std::size_t groupHeaderOffset{};
    unsigned int i{};

    while (sourceOffset < sourceSize) {
        if (i == 0) {
            groupHeaderOffset = destination.size();
            destination.push_back(0);
        }

        const std::size_t firstReferenceOffset{
                sourceOffset > kMaxReferenceDistance ? sourceOffset - kMaxReferenceDistance : 0};
        const std::size_t maxReferenceSize{std::min(kMaxReferenceSize, sourceSize - sourceOffset)};

        std::size_t bestReferenceSize{1};
        std::size_t bestReferenceOffset{};

        for (std::size_t referenceOffset{firstReferenceOffset}; referenceOffset < sourceOffset;
                ++referenceOffset) {
            if (bestReferenceSize >= maxReferenceSize) {
                break;
            }
            if (source[sourceOffset + bestReferenceSize] !=
                    source[referenceOffset + bestReferenceSize]) {
                continue;
            }

            std::size_t referenceSize{};
            while (referenceSize < maxReferenceSize &&
                    source[sourceOffset + referenceSize] ==
                            source[referenceOffset + referenceSize]) {
                ++referenceSize;
            }

            if (referenceSize > bestReferenceSize) {
                bestReferenceSize = referenceSize;
                bestReferenceOffset = referenceOffset;
                if (bestReferenceSize == kMaxReferenceSize) {
                    break;
                }
            }
        }

        if (bestReferenceSize < 3) {
            destination[groupHeaderOffset] =
                    static_cast<std::uint8_t>(destination[groupHeaderOffset] | (1U << (7 - i)));
            destination.push_back(source[sourceOffset++]);
        } else if (bestReferenceSize < 0x12) {
            const auto value{static_cast<std::uint16_t>(
                    ((bestReferenceSize - 2) << 12) | (sourceOffset - bestReferenceOffset - 1))};
            destination.push_back(static_cast<std::uint8_t>(value >> 8));
            destination.push_back(static_cast<std::uint8_t>(value & 0xFF));
            sourceOffset += bestReferenceSize;
        } else {
            const auto distance{static_cast<std::uint16_t>(sourceOffset - bestReferenceOffset - 1)};
            destination.push_back(static_cast<std::uint8_t>(distance >> 8));
            destination.push_back(static_cast<std::uint8_t>(distance & 0xFF));
            destination.push_back(static_cast<std::uint8_t>(bestReferenceSize - 0x12));
            sourceOffset += bestReferenceSize;
        }

        i = (i + 1) % 8;
    }

    return destination;
}

} // namespace

std::optional<std::vector<std::uint8_t>> yaz1Decompress(const ByteSpan data) {
    // Yaz1 data starts with the "Yaz1" magic
    if (data.size() < kHeaderSize || !data.first(4).equals(magic("Yaz1"))) {
        return std::nullopt;
    }

    const auto uncompressedSize{
            static_cast<std::size_t>(detail::readBigEndian<std::uint32_t>(data.data() + 4))};
    if (uncompressedSize > InputData::kMaxSize) {
        return std::nullopt;
    }

    // Start after the 16-byte header
    auto result{decompressBlock(data, kHeaderSize, uncompressedSize)};
    if (!result || result->size() != uncompressedSize) {
        return std::nullopt;
    }

    result->resize(InputData::kMaxSize, 0);
    return result;
}

std::vector<std::uint8_t> yaz1Compress(const ByteSpan data) {
    // Remove the zero padding (decompressed input data is padded with zeroes to 0x2774 bytes)
    const ByteSpan source{withoutTrailingZeroes(data)};
    return wrapCompressed(encodeYaz1(source), source.size());
}

std::vector<std::uint8_t> ctgpCompress(const ByteSpan data) {
    std::vector<std::uint8_t> compressed;
    compressed.reserve(data.size() + (data.size() + 7) / 8);
    for (std::size_t offset{}; offset < data.size(); offset += 8) {
        compressed.push_back(0xFF);
        const ByteSpan chunk{data.subspan(offset, 8)};
        compressed.insert(compressed.end(), chunk.begin(), chunk.end());
    }
    return wrapCompressed(std::move(compressed), data.size());
}

std::vector<std::uint8_t> spCompress(const ByteSpan data) {
    const ByteSpan source{withoutTrailingZeroes(data)};
    return wrapCompressed(encodeYaz1Greedy(source), source.size());
}

} // namespace rkg::input
