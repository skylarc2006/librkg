#ifndef RKG_BYTE_SPAN_HPP
#define RKG_BYTE_SPAN_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace rkg {

/// @brief A non-owning, read-only view over a contiguous sequence of bytes.
class ByteSpan {
    const std::uint8_t *m_data{};
    std::size_t m_size{};

public:
    static constexpr std::size_t kNpos{static_cast<std::size_t>(-1)};

    constexpr ByteSpan() = default;
    constexpr ByteSpan(const std::uint8_t *data, std::size_t size);

    // Implicit so that byte containers can be passed directly wherever a ByteSpan is expected.
    ByteSpan(const std::vector<std::uint8_t> &bytes) : m_data{bytes.data()}, m_size{bytes.size()} {}

    template <std::size_t N>
    constexpr ByteSpan(const std::array<std::uint8_t, N> &bytes)
        : m_data{bytes.data()}, m_size{N} {}

    [[nodiscard]] constexpr const std::uint8_t *data() const {
        return m_data;
    }
    [[nodiscard]] constexpr std::size_t size() const {
        return m_size;
    }
    [[nodiscard]] constexpr bool empty() const {
        return m_size == 0;
    }
    [[nodiscard]] constexpr const std::uint8_t *begin() const {
        return m_data;
    }
    [[nodiscard]] constexpr const std::uint8_t *end() const {
        return m_data + m_size;
    }

    [[nodiscard]] constexpr std::uint8_t operator[](const std::size_t index) const {
        return m_data[index];
    }

    /// @brief Returns a view of `count` bytes starting at `offset`, clamped to the end of the span.
    [[nodiscard]] constexpr ByteSpan subspan(std::size_t offset, std::size_t count = kNpos) const;

    /// @brief Returns a view of the first `count` bytes, clamped to the size of the span.
    [[nodiscard]] constexpr ByteSpan first(const std::size_t count) const {
        return subspan(0, count);
    }

    /// @brief Returns a view of the last `count` bytes, clamped to the size of the span.
    [[nodiscard]] constexpr ByteSpan last(const std::size_t count) const {
        return count >= m_size ? *this : subspan(m_size - count);
    }

    /// @brief Returns whether the span holds exactly the given bytes.
    template <std::size_t N>
    [[nodiscard]] constexpr bool equals(const std::array<std::uint8_t, N> &bytes) const {
        if (m_size != N) {
            return false;
        }
        for (std::size_t i{}; i < N; ++i) {
            if (m_data[i] != bytes[i]) {
                return false;
            }
        }
        return true;
    }

    [[nodiscard]] std::vector<std::uint8_t> toVector() const {
        return {begin(), end()};
    }
};

constexpr ByteSpan::ByteSpan(const std::uint8_t *data, const std::size_t size)
    : m_data{data}, m_size{size} {}

constexpr ByteSpan ByteSpan::subspan(const std::size_t offset, const std::size_t count) const {
    if (offset >= m_size) {
        return ByteSpan{m_data + m_size, 0};
    }
    const std::size_t remaining{m_size - offset};
    return ByteSpan{m_data + offset, count < remaining ? count : remaining};
}

/// @brief Returns the four ASCII characters of a magic string as bytes.
constexpr std::array<std::uint8_t, 4> magic(const char (&text)[5]) {
    return {static_cast<std::uint8_t>(text[0]), static_cast<std::uint8_t>(text[1]),
            static_cast<std::uint8_t>(text[2]), static_cast<std::uint8_t>(text[3])};
}

} // namespace rkg

#endif // RKG_BYTE_SPAN_HPP
