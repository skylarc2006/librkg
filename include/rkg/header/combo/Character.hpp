#ifndef RKG_CHARACTER_HPP
#define RKG_CHARACTER_HPP

#include <cstdint>
#include <ostream>
#include <string_view>
#include <variant>

namespace rkg::header::combo {

enum class Character {
    Mario = 0x00,
    BabyPeach = 0x01,
    Waluigi = 0x02,
    Bowser = 0x03,
    BabyDaisy = 0x04,
    DryBones = 0x05,
    BabyMario = 0x06,
    Luigi = 0x07,
    Toad = 0x08,
    DonkeyKong = 0x09,
    Yoshi = 0x0A,
    Wario = 0x0B,
    BabyLuigi = 0x0C,
    Toadette = 0x0D,
    KoopaTroopa = 0x0E,
    Daisy = 0x0F,
    Peach = 0x10,
    Birdo = 0x11,
    DiddyKong = 0x12,
    KingBoo = 0x13,
    BowserJr = 0x14,
    DryBowser = 0x15,
    FunkyKong = 0x16,
    Rosalina = 0x17,
    SmallMiiOutfitAMale = 0x18,
    SmallMiiOutfitAFemale = 0x19,
    SmallMiiOutfitBMale = 0x1A,
    SmallMiiOutfitBFemale = 0x1B,
    SmallMiiOutfitCMale = 0x1C,
    SmallMiiOutfitCFemale = 0x1D,
    MediumMiiOutfitAMale = 0x1E,
    MediumMiiOutfitAFemale = 0x1F,
    MediumMiiOutfitBMale = 0x20,
    MediumMiiOutfitBFemale = 0x21,
    MediumMiiOutfitCMale = 0x22,
    MediumMiiOutfitCFemale = 0x23,
    LargeMiiOutfitAMale = 0x24,
    LargeMiiOutfitAFemale = 0x25,
    LargeMiiOutfitBMale = 0x26,
    LargeMiiOutfitBFemale = 0x27,
    LargeMiiOutfitCMale = 0x28,
    LargeMiiOutfitCFemale = 0x29,
    MediumMii = 0x2A,
    SmallMii = 0x2B,
    LargeMii = 0x2C,
    MenuPeach = 0x2D,
    MenuDaisy = 0x2E,
    MenuRosalina = 0x2F,
};

enum class CharacterError {
    NonexistentCharacterId,
};

[[nodiscard]] constexpr std::uint8_t toByte(const Character character) {
    return static_cast<std::uint8_t>(character);
}

/// @brief Converts a raw character ID (0x00-0x2F) into a Character.
[[nodiscard]] constexpr std::variant<Character, CharacterError> characterFromByte(
        const std::uint8_t byte) {
    if (byte > toByte(Character::MenuRosalina)) {
        return CharacterError::NonexistentCharacterId;
    }
    return static_cast<Character>(byte);
}

/// @brief Returns whether the character cannot legitimately appear in a ghost file.
///
/// The impossible characters are the Mii Outfit C variants, generic Mii variants (SmallMii,
/// MediumMii, LargeMii), and the menu-only versions of Peach, Daisy, and Rosalina.
[[nodiscard]] constexpr bool isImpossible(const Character character) {
    std::uint8_t characterByte{toByte(character)};
    if (characterByte >= toByte(Character::MediumMii) ||
            characterByte == toByte(Character::SmallMiiOutfitCMale) ||
            characterByte == toByte(Character::SmallMiiOutfitCFemale) ||
            characterByte == toByte(Character::MediumMiiOutfitCMale) ||
            characterByte == toByte(Character::MediumMiiOutfitCFemale) ||
            characterByte == toByte(Character::LargeMiiOutfitCMale) ||
            characterByte == toByte(Character::LargeMiiOutfitCFemale)) {
        return true;
    } else {
        return false;
    }
}

[[nodiscard]] constexpr std::string_view toString(const Character character) {
    switch (character) {
    case Character::Mario:
        return "Mario";
    case Character::BabyPeach:
        return "Baby Peach";
    case Character::Waluigi:
        return "Waluigi";
    case Character::Bowser:
        return "Bowser";
    case Character::BabyDaisy:
        return "Baby Daisy";
    case Character::DryBones:
        return "Dry Bones";
    case Character::BabyMario:
        return "Baby Mario";
    case Character::Luigi:
        return "Luigi";
    case Character::Toad:
        return "Toad";
    case Character::DonkeyKong:
        return "Donkey Kong";
    case Character::Yoshi:
        return "Yoshi";
    case Character::Wario:
        return "Wario";
    case Character::BabyLuigi:
        return "Baby Luigi";
    case Character::Toadette:
        return "Toadette";
    case Character::KoopaTroopa:
        return "Koopa Troopa";
    case Character::Daisy:
        return "Daisy";
    case Character::Peach:
        return "Peach";
    case Character::Birdo:
        return "Birdo";
    case Character::DiddyKong:
        return "Diddy Kong";
    case Character::KingBoo:
        return "King Boo";
    case Character::BowserJr:
        return "Bowser Jr.";
    case Character::DryBowser:
        return "Dry Bowser";
    case Character::FunkyKong:
        return "Funky Kong";
    case Character::Rosalina:
        return "Rosalina";
    case Character::SmallMiiOutfitAMale:
        return "Small Mii Outfit A (Male)";
    case Character::SmallMiiOutfitAFemale:
        return "Small Mii Outfit A (Female)";
    case Character::SmallMiiOutfitBMale:
        return "Small Mii Outfit B (Male)";
    case Character::SmallMiiOutfitBFemale:
        return "Small Mii Outfit B (Female)";
    case Character::SmallMiiOutfitCMale:
        return "Small Mii Outfit C (Male)";
    case Character::SmallMiiOutfitCFemale:
        return "Small Mii Outfit C (Female)";
    case Character::MediumMiiOutfitAMale:
        return "Medium Mii Outfit A (Male)";
    case Character::MediumMiiOutfitAFemale:
        return "Medium Mii Outfit A (Female)";
    case Character::MediumMiiOutfitBMale:
        return "Medium Mii Outfit B (Male)";
    case Character::MediumMiiOutfitBFemale:
        return "Medium Mii Outfit B (Female)";
    case Character::MediumMiiOutfitCMale:
        return "Medium Mii Outfit C (Male)";
    case Character::MediumMiiOutfitCFemale:
        return "Medium Mii Outfit C (Female)";
    case Character::LargeMiiOutfitAMale:
        return "Large Mii Outfit A (Male)";
    case Character::LargeMiiOutfitAFemale:
        return "Large Mii Outfit A (Female)";
    case Character::LargeMiiOutfitBMale:
        return "Large Mii Outfit B (Male)";
    case Character::LargeMiiOutfitBFemale:
        return "Large Mii Outfit B (Female)";
    case Character::LargeMiiOutfitCMale:
        return "Large Mii Outfit C (Male)";
    case Character::LargeMiiOutfitCFemale:
        return "Large Mii Outfit C (Female)";
    case Character::MediumMii:
        return "Medium Mii";
    case Character::SmallMii:
        return "Small Mii";
    case Character::LargeMii:
        return "Large Mii";
    case Character::MenuPeach:
        return "Peach (Menu)";
    case Character::MenuDaisy:
        return "Daisy (Menu)";
    case Character::MenuRosalina:
        return "Rosalina (Menu)";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const Character character) {
    return out << toString(character);
}

} // namespace rkg::header::combo

#endif // RKG_CHARACTER_HPP
