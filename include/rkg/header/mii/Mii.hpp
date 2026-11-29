#ifndef RKG_MII_HPP
#define RKG_MII_HPP

#include <array>
#include <cstdint>
#include <filesystem>
#include <rkg/ByteSpan.hpp>
#include <rkg/DateTime.hpp>
#include <rkg/header/mii/Birthday.hpp>
#include <rkg/header/mii/Build.hpp>
#include <rkg/header/mii/Eyebrows.hpp>
#include <rkg/header/mii/Eyes.hpp>
#include <rkg/header/mii/FacialHair.hpp>
#include <rkg/header/mii/FavoriteColor.hpp>
#include <rkg/header/mii/Glasses.hpp>
#include <rkg/header/mii/Hair.hpp>
#include <rkg/header/mii/Head.hpp>
#include <rkg/header/mii/Lips.hpp>
#include <rkg/header/mii/MiiType.hpp>
#include <rkg/header/mii/Mole.hpp>
#include <rkg/header/mii/Nose.hpp>
#include <string>
#include <string_view>
#include <variant>

namespace rkg::header::mii {

/// @brief A fully parsed Mii, as stored in the Wii's 74-byte (0x4A) Mii data format.
///
/// The binary layout is documented at http://wiibrew.org/wiki/Mii_Data#Mii_format.
class Mii {
public:
    enum class ErrorKind {
        /// @brief The data was not exactly 0x4A bytes long.
        InvalidLength,
        /// @brief The Mii name or creator name is not valid UTF-16.
        NameInvalid,
        /// @brief A favorite color field could not be parsed.
        FavoriteColorInvalid,
        /// @brief A Mii type field could not be parsed.
        MiiTypeInvalid,
        /// @brief A file I/O operation failed.
        IOError,
    };

    using Error = std::variant<ErrorKind, Birthday::Error, Build::Error, Head::Error, Hair::Error,
            Eyebrows::Error, Eyes::Error, Nose::Error, Lips::Error, Glasses::Error,
            FacialHair::Error, Mole::Error>;

    static constexpr std::size_t kSize{0x4A};
    /// @brief The longest name (in UTF-16 code units) a Mii or its creator can have.
    static constexpr std::size_t kMaxNameLength{10};

private:
    /// @brief Bits from the original data not derived from any field, OR'd back into place when
    /// rebuilding rawData(). All zero for a Mii not parsed from data
    std::array<std::uint8_t, kSize> m_reserved{};
    bool m_isGirl{};
    Birthday m_birthday{};
    FavoriteColor m_favoriteColor{FavoriteColor::Red};
    bool m_isFavorite{};
    std::string m_name{};
    Build m_build{};
    MiiType m_miiType{MiiType::Normal};
    DateTime m_creationDate{};
    /// @brief The full Mii ID, including the type bits and creation timestamp
    std::uint32_t m_miiId{};
    std::uint32_t m_systemId{};
    Head m_head{};
    bool m_mingleOff{};
    bool m_downloaded{};
    Hair m_hair{};
    Eyebrows m_eyebrows{};
    Eyes m_eyes{};
    Nose m_nose{};
    Lips m_lips{};
    Glasses m_glasses{};
    FacialHair m_facialHair{};
    Mole m_mole{};
    std::string m_creatorName{};

    /// @brief Builds the raw Mii data from the fields alone, leaving bits not owned by any field 0
    [[nodiscard]] std::array<std::uint8_t, kSize> fieldBytes() const;

public:
    /// @brief Constructs the default "no name" Mii
    Mii();

    Mii(bool isGirl, Birthday birthday, FavoriteColor favoriteColor, bool isFavorite,
            std::string name, Build build, MiiType miiType, DateTime creationDate,
            std::uint32_t systemId, Head head, bool mingleEnabled, bool downloaded, Hair hair,
            Eyebrows eyebrows, Eyes eyes, Nose nose, Lips lips, Glasses glasses,
            FacialHair facialHair, Mole mole, std::string creatorName);

    /// @brief Parses a Mii from 74 (0x4A) bytes of Mii data
    [[nodiscard]] static std::variant<Mii, Error> createFromBytes(ByteSpan bytes);

    /// @brief Parses a Mii from a raw Mii file or an RKG ghost file.
    ///
    /// If the file begins with the "RKGD" magic, the Mii data is read from offset 0x3C
    [[nodiscard]] static std::variant<Mii, Error> createFromFile(const std::filesystem::path &path);

    /// @brief Writes the Mii's raw data to a file, creating or truncating it as needed
    [[nodiscard]] std::variant<std::monostate, Error> saveToFile(
            const std::filesystem::path &path) const;

    /// @brief Returns the raw 74-byte Mii data
    [[nodiscard]] std::array<std::uint8_t, kSize> rawData() const;

    [[nodiscard]] bool isGirl() const {
        return m_isGirl;
    }
    void setIsGirl(const bool isGirl) {
        m_isGirl = isGirl;
    }

    [[nodiscard]] Birthday birthday() const {
        return m_birthday;
    }
    void setBirthday(Birthday birthday);

    [[nodiscard]] FavoriteColor favoriteColor() const {
        return m_favoriteColor;
    }
    void setFavoriteColor(const FavoriteColor favoriteColor) {
        m_favoriteColor = favoriteColor;
    }

    [[nodiscard]] bool isFavorite() const {
        return m_isFavorite;
    }
    void setIsFavorite(const bool isFavorite) {
        m_isFavorite = isFavorite;
    }

    /// @brief Returns the Mii's name as UTF-8.
    [[nodiscard]] const std::string &name() const {
        return m_name;
    }
    /// @brief Sets the Mii's name. Names longer than 10 UTF-16 code units, or which are not valid
    /// UTF-8, are ignored.
    void setName(std::string_view name);

    [[nodiscard]] Build build() const {
        return m_build;
    }
    void setBuild(const Build build) {
        m_build = build;
    }

    [[nodiscard]] MiiType miiType() const {
        return m_miiType;
    }
    /// @brief Sets the Mii type and updates the type bits of the Mii ID.
    void setMiiType(MiiType miiType);

    [[nodiscard]] const DateTime &creationDate() const {
        return m_creationDate;
    }
    /// @brief Sets the creation date and updates the timestamp bits of the Mii ID.
    void setCreationDate(const DateTime &creationDate);

    /// @brief Returns the full Mii ID, which encodes both the type and creation timestamp.
    [[nodiscard]] std::uint32_t miiId() const {
        return m_miiId;
    }

    /// @brief Returns the ID of the Wii console that created the Mii.
    [[nodiscard]] std::uint32_t systemId() const {
        return m_systemId;
    }
    void setSystemId(const std::uint32_t systemId) {
        m_systemId = systemId;
    }

    [[nodiscard]] Head head() const {
        return m_head;
    }
    void setHead(const Head head) {
        m_head = head;
    }

    [[nodiscard]] bool isMingleEnabled() const {
        return !m_mingleOff;
    }
    void setMingleEnabled(const bool enabled) {
        m_mingleOff = !enabled;
    }

    /// @brief Returns whether the Mii was downloaded from the Mii Channel
    [[nodiscard]] bool downloaded() const {
        return m_downloaded;
    }
    void setDownloaded(const bool downloaded) {
        m_downloaded = downloaded;
    }

    [[nodiscard]] Hair hair() const {
        return m_hair;
    }
    void setHair(const Hair hair) {
        m_hair = hair;
    }

    [[nodiscard]] Eyebrows eyebrows() const {
        return m_eyebrows;
    }
    void setEyebrows(const Eyebrows eyebrows) {
        m_eyebrows = eyebrows;
    }

    [[nodiscard]] Eyes eyes() const {
        return m_eyes;
    }
    void setEyes(const Eyes eyes) {
        m_eyes = eyes;
    }

    [[nodiscard]] Nose nose() const {
        return m_nose;
    }
    void setNose(const Nose nose) {
        m_nose = nose;
    }

    [[nodiscard]] Lips lips() const {
        return m_lips;
    }
    void setLips(const Lips lips) {
        m_lips = lips;
    }

    [[nodiscard]] Glasses glasses() const {
        return m_glasses;
    }
    void setGlasses(const Glasses glasses) {
        m_glasses = glasses;
    }

    [[nodiscard]] FacialHair facialHair() const {
        return m_facialHair;
    }
    void setFacialHair(const FacialHair facialHair) {
        m_facialHair = facialHair;
    }

    [[nodiscard]] Mole mole() const {
        return m_mole;
    }
    void setMole(const Mole mole) {
        m_mole = mole;
    }

    /// @brief Returns the name of the player who created the Mii as UTF-8
    [[nodiscard]] const std::string &creatorName() const {
        return m_creatorName;
    }
    /// @brief Sets the creator name. Names longer than 10 UTF-16 code units, or which are not
    /// valid UTF-8, are ignored
    void setCreatorName(std::string_view creatorName);

    /// @brief Compares Miis by their fields only. Leftover padding bits from parsed data are
    /// ignored
    bool operator==(const Mii &other) const;
    bool operator!=(const Mii &other) const {
        return !(*this == other);
    }
};

} // namespace rkg::header::mii

#endif // RKG_MII_HPP
