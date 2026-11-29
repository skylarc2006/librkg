#ifndef RKG_UTF16_HPP
#define RKG_UTF16_HPP

#include <optional>
#include <rkg/ByteSpan.hpp>
#include <string>
#include <string_view>
#include <vector>

namespace rkg::detail {

/// @brief Decodes big-endian UTF-16 into UTF-8, stopping at the first null character.
///
/// Returns std::nullopt if the data contains an unpaired surrogate.
[[nodiscard]] std::optional<std::string> utf16BeToUtf8(ByteSpan bytes);

/// @brief Encodes UTF-8 as UTF-16 code units.
///
/// Returns std::nullopt if the string is not valid UTF-8.
[[nodiscard]] std::optional<std::u16string> utf8ToUtf16(std::string_view string);

/// @brief Encodes UTF-16 code units as big-endian bytes (without a null terminator).
[[nodiscard]] std::vector<std::uint8_t> utf16ToBigEndianBytes(std::u16string_view string);

} // namespace rkg::detail

#endif // RKG_UTF16_HPP
