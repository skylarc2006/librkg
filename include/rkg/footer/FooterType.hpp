#ifndef RKG_FOOTER_TYPE_HPP
#define RKG_FOOTER_TYPE_HPP

#include <cstdint>
#include <rkg/footer/ctgp/CTGPFooter.hpp>
#include <rkg/footer/sp/SPFooter.hpp>
#include <variant>
#include <vector>

namespace rkg::footer {

/// @brief A footer attached to an RKG file after its input data: a CTGP footer, an MKW-SP footer,
/// or the raw bytes of a footer whose format is not recognized
class FooterType {
public:
    using Variant = std::variant<ctgp::CTGPFooter, sp::SPFooter, std::vector<std::uint8_t>>;

private:
    Variant m_footer;

public:
    // Implicit so that footers can be passed directly wherever a FooterType is expected.
    FooterType(ctgp::CTGPFooter footer) : m_footer{std::move(footer)} {}
    FooterType(sp::SPFooter footer) : m_footer{std::move(footer)} {}
    /// @brief Constructs an unrecognized footer from its raw bytes.
    explicit FooterType(std::vector<std::uint8_t> unknownFooter)
        : m_footer{std::move(unknownFooter)} {}

    [[nodiscard]] bool isCtgp() const {
        return std::holds_alternative<ctgp::CTGPFooter>(m_footer);
    }
    [[nodiscard]] bool isSp() const {
        return std::holds_alternative<sp::SPFooter>(m_footer);
    }
    [[nodiscard]] bool isUnknown() const {
        return std::holds_alternative<std::vector<std::uint8_t>>(m_footer);
    }

    /// @brief Returns the CTGP footer, or nullptr if this is not a CTGP footer.
    [[nodiscard]] const ctgp::CTGPFooter *ctgpFooter() const {
        return std::get_if<ctgp::CTGPFooter>(&m_footer);
    }
    [[nodiscard]] ctgp::CTGPFooter *ctgpFooter() {
        return std::get_if<ctgp::CTGPFooter>(&m_footer);
    }

    /// @brief Returns the SP footer, or nullptr if this is not an SP footer.
    [[nodiscard]] const sp::SPFooter *spFooter() const {
        return std::get_if<sp::SPFooter>(&m_footer);
    }
    [[nodiscard]] sp::SPFooter *spFooter() {
        return std::get_if<sp::SPFooter>(&m_footer);
    }

    /// @brief Returns the bytes of an unrecognized footer, or nullptr if the footer is recognized.
    [[nodiscard]] const std::vector<std::uint8_t> *unknownFooter() const {
        return std::get_if<std::vector<std::uint8_t>>(&m_footer);
    }

    [[nodiscard]] const Variant &variant() const {
        return m_footer;
    }
    [[nodiscard]] Variant &variant() {
        return m_footer;
    }

    /// @brief Returns the raw bytes of the footer (excluding the file's trailing CRC-32)
    [[nodiscard]] std::vector<std::uint8_t> rawData() const {
        if (const auto *footer{ctgpFooter()}) {
            return footer->rawData();
        }
        if (const auto *footer{spFooter()}) {
            return footer->rawData();
        }
        return *unknownFooter();
    }
};

} // namespace rkg::footer

#endif // RKG_FOOTER_TYPE_HPP
