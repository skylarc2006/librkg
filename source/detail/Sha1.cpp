#include <rkg/detail/Bits.hpp>
#include <rkg/detail/Sha1.hpp>

namespace rkg::detail {

namespace {

constexpr std::uint32_t rotateLeft(const std::uint32_t value, const unsigned int distance) {
    return (value << distance) | (value >> (32 - distance));
}

void processBlock(std::array<std::uint32_t, 5> &state, const std::uint8_t *block) {
    std::array<std::uint32_t, 80> words{};
    for (std::size_t i{}; i < 16; ++i) {
        words[i] = readBigEndian<std::uint32_t>(block + i * 4);
    }
    for (std::size_t i{16}; i < 80; ++i) {
        words[i] = rotateLeft(words[i - 3] ^ words[i - 8] ^ words[i - 14] ^ words[i - 16], 1);
    }

    auto [a, b, c, d, e]{state};

    for (std::size_t i{}; i < 80; ++i) {
        std::uint32_t f{};
        std::uint32_t k{};
        if (i < 20) {
            f = (b & c) | (~b & d);
            k = 0x5A827999;
        } else if (i < 40) {
            f = b ^ c ^ d;
            k = 0x6ED9EBA1;
        } else if (i < 60) {
            f = (b & c) | (b & d) | (c & d);
            k = 0x8F1BBCDC;
        } else {
            f = b ^ c ^ d;
            k = 0xCA62C1D6;
        }

        const std::uint32_t temp{rotateLeft(a, 5) + f + e + k + words[i]};
        e = d;
        d = c;
        c = rotateLeft(b, 30);
        b = a;
        a = temp;
    }

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
}

} // namespace

std::array<std::uint8_t, 0x14> computeSha1(const ByteSpan data) {
    std::array<std::uint32_t, 5> state{0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};

    std::size_t offset{};
    for (; offset + 64 <= data.size(); offset += 64) {
        processBlock(state, data.data() + offset);
    }

    // pad the final block(s) with 0x80, zeros, then the message length in bits
    std::array<std::uint8_t, 128> tail{};
    const std::size_t remaining{data.size() - offset};
    for (std::size_t i{}; i < remaining; ++i) {
        tail[i] = data[offset + i];
    }
    tail[remaining] = 0x80;
    const std::size_t tailSize{remaining + 9 <= 64 ? 64U : 128U};
    const std::uint64_t messageLength{data.size()};
    writeBigEndian(tail.data() + tailSize - 8, messageLength * 8);

    for (std::size_t i{}; i < tailSize; i += 64) {
        processBlock(state, tail.data() + i);
    }

    std::array<std::uint8_t, 0x14> digest{};
    for (std::size_t i{}; i < state.size(); ++i) {
        writeBigEndian(digest.data() + i * 4, state[i]);
    }
    return digest;
}

} // namespace rkg::detail
