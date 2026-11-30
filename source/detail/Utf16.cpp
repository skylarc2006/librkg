#include <rkg/detail/Bits.hpp>
#include <rkg/detail/Utf16.hpp>

namespace rkg::detail {

namespace {

void appendUtf8(std::string &out, const char32_t codePoint) {
    if (codePoint < 0x80) {
        out.push_back(static_cast<char>(codePoint));
    } else if (codePoint < 0x800) {
        out.push_back(static_cast<char>(0xC0 | (codePoint >> 6)));
        out.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
    } else if (codePoint < 0x10000) {
        out.push_back(static_cast<char>(0xE0 | (codePoint >> 12)));
        out.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
    } else {
        out.push_back(static_cast<char>(0xF0 | (codePoint >> 18)));
        out.push_back(static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
    }
}

constexpr bool isHighSurrogate(const char32_t unit) {
    return unit >= 0xD800 && unit <= 0xDBFF;
}

constexpr bool isLowSurrogate(const char32_t unit) {
    return unit >= 0xDC00 && unit <= 0xDFFF;
}

} // namespace

std::optional<std::string> utf16BeToUtf8(const ByteSpan bytes) {
    std::u16string units;
    for (std::size_t i{}; i + 1 < bytes.size(); i += 2) {
        const auto unit{static_cast<char16_t>(readBigEndian<std::uint16_t>(bytes.data() + i))};
        if (unit == 0) {
            break;
        }
        units.push_back(unit);
    }

    std::string result;
    for (std::size_t i{}; i < units.size(); ++i) {
        const char32_t unit{units[i]};
        if (isHighSurrogate(unit)) {
            if (i + 1 >= units.size() || !isLowSurrogate(units[i + 1])) {
                return std::nullopt;
            }
            const char32_t low{units[++i]};
            appendUtf8(result, 0x10000 + ((unit - 0xD800) << 10) + (low - 0xDC00));
        } else if (isLowSurrogate(unit)) {
            return std::nullopt;
        } else {
            appendUtf8(result, unit);
        }
    }
    return result;
}

std::optional<std::u16string> utf8ToUtf16(const std::string_view string) {
    std::u16string result;
    std::size_t i{};
    while (i < string.size()) {
        const auto lead{static_cast<unsigned char>(string[i])};
        std::size_t length{};
        char32_t codePoint{};
        char32_t minimum{};

        if (lead < 0x80) {
            length = 1;
            codePoint = lead;
        } else if ((lead & 0xE0) == 0xC0) {
            length = 2;
            codePoint = lead & 0x1FU;
            minimum = 0x80;
        } else if ((lead & 0xF0) == 0xE0) {
            length = 3;
            codePoint = lead & 0x0FU;
            minimum = 0x800;
        } else if ((lead & 0xF8) == 0xF0) {
            length = 4;
            codePoint = lead & 0x07U;
            minimum = 0x10000;
        } else {
            return std::nullopt;
        }

        if (i + length > string.size()) {
            return std::nullopt;
        }
        for (std::size_t j{1}; j < length; ++j) {
            const auto continuation{static_cast<unsigned char>(string[i + j])};
            if ((continuation & 0xC0) != 0x80) {
                return std::nullopt;
            }
            codePoint = (codePoint << 6) | (continuation & 0x3FU);
        }
        if (codePoint < minimum || codePoint > 0x10FFFF ||
                (codePoint >= 0xD800 && codePoint <= 0xDFFF)) {
            return std::nullopt;
        }

        if (codePoint >= 0x10000) {
            const char32_t offset{codePoint - 0x10000};
            result.push_back(static_cast<char16_t>(0xD800 + (offset >> 10)));
            result.push_back(static_cast<char16_t>(0xDC00 + (offset & 0x3FF)));
        } else {
            result.push_back(static_cast<char16_t>(codePoint));
        }
        i += length;
    }
    return result;
}

std::vector<std::uint8_t> utf16ToBigEndianBytes(const std::u16string_view string) {
    std::vector<std::uint8_t> bytes;
    bytes.reserve(string.size() * 2);
    for (const char16_t unit : string) {
        bytes.push_back(static_cast<std::uint8_t>(unit >> 8));
        bytes.push_back(static_cast<std::uint8_t>(unit & 0xFF));
    }
    return bytes;
}

} // namespace rkg::detail
