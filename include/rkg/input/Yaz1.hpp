#ifndef RKG_YAZ1_HPP
#define RKG_YAZ1_HPP

#include <cstdint>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <vector>

namespace rkg::input {

/// @brief Decompresses Yaz1 data into raw input data, zero-padded to 0x2774 bytes.
///
/// The data must begin with the "Yaz1" magic, followed by the uncompressed size as a big-endian
/// u32 and 8 bytes of padding. Returns std::nullopt if the magic is missing, the uncompressed size
/// exceeds 0x2774 bytes, or the data is truncated or malformed
[[nodiscard]] std::optional<std::vector<std::uint8_t>> yaz1Decompress(ByteSpan data);

/// @brief Compresses data with vanilla Mario Kart Wii's Yaz1 encoder.
///
/// Trailing zero bytes are removed first. The result begins with the size of the Yaz1 section as a
/// big-endian u32, followed by the "Yaz1" magic, the uncompressed size, 8 bytes of padding, and the
/// compressed data padded to a multiple of 4 bytes
[[nodiscard]] std::vector<std::uint8_t> yaz1Compress(ByteSpan data);

/// @brief Compresses data with CTGP-R's Yaz1 variant, which stores every byte as a literal.
///
/// The output format is the same as yaz1Compress(), but trailing zero bytes are kept
[[nodiscard]] std::vector<std::uint8_t> ctgpCompress(ByteSpan data);

/// @brief Compresses data with MKW-SP's Yaz1 encoder, which matches greedily without lookahead.
///
/// The output format is the same as yaz1Compress()
[[nodiscard]] std::vector<std::uint8_t> spCompress(ByteSpan data);

} // namespace rkg::input

#endif // RKG_YAZ1_HPP
