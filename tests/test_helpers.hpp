#ifndef TEST_HELPERS_HPP
#define TEST_HELPERS_HPP

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

/// @brief Returns the path of a file in the test_ghosts directory, searching upward from the
/// current directory so the tests can run from the repository root, build/, or test_ghosts/
inline std::filesystem::path ghostPath(const std::string &name) {
    static const std::filesystem::path ghostsDirectory{[] {
        std::filesystem::path directory{std::filesystem::current_path()};
        while (true) {
            if (std::filesystem::is_directory(directory / "test_ghosts")) {
                return directory / "test_ghosts";
            }
            if (directory == directory.parent_path()) {
                return std::filesystem::current_path();
            }
            directory = directory.parent_path();
        }
    }()};
    return ghostsDirectory / name;
}

/// @brief Reads the entire contents of a file as raw bytes
inline std::vector<std::uint8_t> readBytes(const std::filesystem::path &path) {
    std::ifstream file{path, std::ios::binary};
    return {std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}};
}

#endif // TEST_HELPERS_HPP
