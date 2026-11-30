#include <fstream>
#include <iterator>
#include <rkg/detail/File.hpp>

namespace rkg::detail {

std::optional<std::vector<std::uint8_t>> readFile(const std::filesystem::path &path,
        const std::size_t maxSize) {
    std::ifstream file{path, std::ios::binary};
    if (!file) {
        return std::nullopt;
    }

    std::vector<std::uint8_t> bytes;
    char byte{};
    while (bytes.size() < maxSize && file.get(byte)) {
        bytes.push_back(static_cast<std::uint8_t>(byte));
    }

    if (file.bad()) {
        return std::nullopt;
    }
    return bytes;
}

bool writeFile(const std::filesystem::path &path, const ByteSpan bytes) {
    std::ofstream file{path, std::ios::binary | std::ios::trunc};
    if (!file) {
        return false;
    }

    for (const std::uint8_t byte : bytes) {
        file.put(static_cast<char>(byte));
    }
    return static_cast<bool>(file);
}

} // namespace rkg::detail
