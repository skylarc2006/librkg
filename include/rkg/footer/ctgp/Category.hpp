#ifndef RKG_CATEGORY_HPP
#define RKG_CATEGORY_HPP

#include <cstdint>
#include <ostream>
#include <string_view>
#include <utility>
#include <variant>

namespace rkg::footer::ctgp {

/// @brief What CTGP categorizes a run as.
enum class Category {
    NoShortcut,
    Normal,
    Shortcut,
    Glitch,
    NoShortcutTAS,
    NormalTAS,
    ShortcutTAS,
    GlitchTAS,
    NoShortcut200cc,
    Normal200cc,
    Shortcut200cc,
    Glitch200cc,
    NoShortcut200ccTAS,
    Normal200ccTAS,
    Shortcut200ccTAS,
    Glitch200ccTAS,
};

enum class CategoryError {
    NonexistentCategory,
};

/// @brief Converts the raw CTGP footer category and shortcut bytes into a Category.
[[nodiscard]] constexpr std::variant<Category, CategoryError> categoryFromBytes(
        const std::uint8_t category, const std::uint8_t shortcut) {
    switch (category) {
    case 0x00:
        return shortcut == 0 ? Category::Normal : Category::Shortcut;
    case 0x01:
        return Category::Glitch;
    case 0x02:
        return Category::NoShortcut;
    case 0x03:
        return shortcut == 0 ? Category::NormalTAS : Category::ShortcutTAS;
    case 0x13:
        return Category::GlitchTAS;
    case 0x23:
        return Category::NoShortcutTAS;
    case 0x04:
        return shortcut == 0 ? Category::Normal200cc : Category::Shortcut200cc;
    case 0x05:
        return Category::Glitch200cc;
    case 0x06:
        return Category::NoShortcut200cc;
    case 0x07:
        return shortcut == 0 ? Category::Normal200ccTAS : Category::Shortcut200ccTAS;
    case 0x17:
        return Category::Glitch200ccTAS;
    case 0x27:
        return Category::NoShortcut200ccTAS;
    default:
        return CategoryError::NonexistentCategory;
    }
}

/// @brief Returns the raw (category byte, shortcut byte) pair that encodes a Category.
[[nodiscard]] constexpr std::pair<std::uint8_t, std::uint8_t> toBytes(const Category category) {
    switch (category) {
    case Category::Normal:
        return {0x00, 0x00};
    case Category::Shortcut:
        return {0x00, 0x01};
    case Category::Glitch:
        return {0x01, 0x00};
    case Category::NoShortcut:
        return {0x02, 0x00};
    case Category::NormalTAS:
        return {0x03, 0x00};
    case Category::ShortcutTAS:
        return {0x03, 0x01};
    case Category::GlitchTAS:
        return {0x13, 0x00};
    case Category::NoShortcutTAS:
        return {0x23, 0x00};
    case Category::Normal200cc:
        return {0x04, 0x00};
    case Category::Shortcut200cc:
        return {0x04, 0x01};
    case Category::Glitch200cc:
        return {0x05, 0x00};
    case Category::NoShortcut200cc:
        return {0x06, 0x00};
    case Category::Normal200ccTAS:
        return {0x07, 0x00};
    case Category::Shortcut200ccTAS:
        return {0x07, 0x01};
    case Category::Glitch200ccTAS:
        return {0x17, 0x00};
    case Category::NoShortcut200ccTAS:
        return {0x27, 0x00};
    }
    return {0x00, 0x00};
}

[[nodiscard]] constexpr std::string_view toString(const Category category) {
    switch (category) {
    case Category::NoShortcut:
        return "No Shortcut";
    case Category::Normal:
        return "Normal";
    case Category::Shortcut:
        return "Shortcut";
    case Category::Glitch:
        return "Glitch";
    case Category::NoShortcutTAS:
        return "No Shortcut (TAS)";
    case Category::NormalTAS:
        return "Normal (TAS)";
    case Category::ShortcutTAS:
        return "Shortcut (TAS)";
    case Category::GlitchTAS:
        return "Glitch (TAS)";
    case Category::NoShortcut200cc:
        return "No Shortcut (200cc)";
    case Category::Normal200cc:
        return "Normal (200cc)";
    case Category::Shortcut200cc:
        return "Shortcut (200cc)";
    case Category::Glitch200cc:
        return "Glitch (200cc)";
    case Category::NoShortcut200ccTAS:
        return "No Shortcut (200cc) (TAS)";
    case Category::Normal200ccTAS:
        return "Normal (200cc) (TAS)";
    case Category::Shortcut200ccTAS:
        return "Shortcut (200cc) (TAS)";
    case Category::Glitch200ccTAS:
        return "Glitch (200cc) (TAS)";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const Category category) {
    return out << toString(category);
}

} // namespace rkg::footer::ctgp

#endif // RKG_CATEGORY_HPP
