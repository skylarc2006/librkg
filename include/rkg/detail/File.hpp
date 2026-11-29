#ifndef RKG_FILE_HPP
#define RKG_FILE_HPP

#include <cstdint>
#include <filesystem>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <vector>

namespace rkg::detail {

/// @brief Reads up to `maxSize` bytes of a file, or std::nullopt if the file cannot be read.
[[nodiscard]] std::optional<std::vector<std::uint8_t>> readFile(const std::filesystem::path &path,
        std::size_t maxSize = static_cast<std::size_t>(-1));

/// @brief Writes bytes to a file, creating or truncating it. Returns whether it succeeded.
[[nodiscard]] bool writeFile(const std::filesystem::path &path, ByteSpan bytes);

} // namespace rkg::detail

#endif // RKG_FILE_HPP
