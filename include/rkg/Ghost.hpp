#ifndef RKG_GHOST_HPP
#define RKG_GHOST_HPP

#include <cstdint>
#include <filesystem>
#include <optional>
#include <rkg/ByteSpan.hpp>
#include <rkg/Shroomstrat.hpp>
#include <rkg/footer/FooterType.hpp>
#include <rkg/header/Header.hpp>
#include <rkg/input/InputData.hpp>
#include <variant>
#include <vector>

namespace rkg {

/// @brief A fully parsed Mario Kart Wii RKG ghost file.
///
/// Holds the file header, the input data, and an optional footer (CTGP, MKW-SP, or unknown).
class Ghost {
public:
    enum class ErrorKind {
        /// @brief The data is shorter than a ghost file can be, or shorter than its input data.
        DataLengthTooShort,
        /// @brief A file I/O operation failed.
        IOError,
    };

    using Error = std::variant<ErrorKind, header::Header::Error, input::InputData::Error>;

private:
    header::Header m_header;
    input::InputData m_inputData;
    std::optional<footer::FooterType> m_footer{};
    /// @brief Whether an existing footer is kept when saving.
    bool m_shouldPreserveExternalFooter{};

    Ghost(header::Header header, input::InputData inputData,
            std::optional<footer::FooterType> footer);

    /// @brief Returns the compression method the input data is written with: the footer's method
    /// if it is preserved, and vanilla otherwise.
    [[nodiscard]] input::CompressionMethod effectiveCompressionMethod() const;

    [[nodiscard]] std::variant<std::vector<std::uint8_t>, Error> headerAndInputBytes() const;

public:
    /// @brief Creates a ghost without a footer from a header and input data, syncing the header's
    /// compression flag and decompressed input data length with the input data.
    Ghost(header::Header header, input::InputData inputData);

    /// @brief Parses a ghost from an RKG file.
    [[nodiscard]] static std::variant<Ghost, Error> createFromFile(
            const std::filesystem::path &path);

    /// @brief Parses a ghost from the bytes of an RKG file, detecting any CTGP or SP footer.
    [[nodiscard]] static std::variant<Ghost, Error> createFromBytes(ByteSpan bytes);

    /// @brief Updates the ghost SHA1 stored in the CTGP footer, if there is one.
    [[nodiscard]] std::variant<std::monostate, Error> updateGhostSha1();

    /// @brief Updates the ghost SHA1 and writes the ghost to a file.
    [[nodiscard]] std::variant<std::monostate, Error> saveToFile(const std::filesystem::path &path);

    /// @brief Sets whether the input data is compressed, in both the input data and the header.
    void setInputDataCompressed(bool compressed);

    /// @brief Returns the raw file, reflecting the current state of every field.
    ///
    /// The input data's compression method and the header's compression flag and decompressed
    /// input data length are synced with the input data. Fails if the uncompressed input data
    /// would exceed 0x2774 bytes.
    [[nodiscard]] std::variant<std::vector<std::uint8_t>, Error> rawData();

    [[nodiscard]] const header::Header &header() const {
        return m_header;
    }
    [[nodiscard]] header::Header &header() {
        return m_header;
    }

    [[nodiscard]] const input::InputData &inputData() const {
        return m_inputData;
    }
    [[nodiscard]] input::InputData &inputData() {
        return m_inputData;
    }

    [[nodiscard]] const std::optional<footer::FooterType> &footer() const {
        return m_footer;
    }
    [[nodiscard]] std::optional<footer::FooterType> &footer() {
        return m_footer;
    }

    /// @brief Returns the ghost's shroomstrat.
    ///
    /// If a CTGP footer or an MKW-SP footer (version 1 or above) is present and preserved, the
    /// footer's shroomstrat is used. Otherwise it is estimated from the input data, which may be
    /// inaccurate if the item button is pressed during a cannon, after a respawn, while spun out,
    /// or otherwise while losing mushrooms early.
    [[nodiscard]] Shroomstrat shroomstrat() const;

    /// @brief Returns the CRC-32 of the header and input data, excluding any footer.
    [[nodiscard]] std::variant<std::uint32_t, Error> baseCrc32() const;

    /// @brief Returns the CRC-32 of the entire raw file excluding its final 4 bytes.
    [[nodiscard]] std::variant<std::uint32_t, Error> fileCrc32();

    [[nodiscard]] bool shouldPreserveExternalFooter() const {
        return m_shouldPreserveExternalFooter;
    }
    void setShouldPreserveExternalFooter(const bool shouldPreserve) {
        m_shouldPreserveExternalFooter = shouldPreserve;
    }
};

} // namespace rkg

#endif // RKG_GHOST_HPP
