#ifndef RKG_SHA1_HPP
#define RKG_SHA1_HPP

#include <array>
#include <cstdint>
#include <rkg/ByteSpan.hpp>

namespace rkg::detail {

/// @brief Computes the SHA-1 hash of the given data.
[[nodiscard]] std::array<std::uint8_t, 0x14> computeSha1(ByteSpan data);

} // namespace rkg::detail

#endif // RKG_SHA1_HPP
