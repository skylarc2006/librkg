#ifndef RKG_STICK_INPUT_HPP
#define RKG_STICK_INPUT_HPP

#include <array>
#include <cstdint>
#include <rkg/header/Controller.hpp>
#include <variant>

namespace rkg::input {

/// @brief An analog stick input, with each axis encoded as a value from 0 to 14 (7 is neutral)
class StickInput {
public:
    enum class Error {
        /// @brief An axis value exceeds 14
        InvalidStickInput,
    };

    static constexpr std::uint16_t kMaxAxis{14};

private:
    std::uint16_t m_x{};
    std::uint16_t m_y{};

    constexpr StickInput(std::uint16_t x, std::uint16_t y);

public:
    constexpr StickInput() = default;

    [[nodiscard]] static constexpr std::variant<StickInput, Error> create(std::uint16_t x,
            std::uint16_t y);

    /// @brief Reads a stick input from its byte, where x is the high nibble and y the low nibble
    [[nodiscard]] static constexpr std::variant<StickInput, Error> fromByte(std::uint8_t byte);

    /// @brief Returns the stick input as a byte; see fromByte()
    [[nodiscard]] constexpr std::uint8_t toByte() const {
        return static_cast<std::uint8_t>((m_x << 4) | m_y);
    }

    /// @brief Returns whether the stick input is impossible to produce with the given controller
    [[nodiscard]] constexpr bool isImpossible(header::Controller controller) const;

    [[nodiscard]] constexpr std::uint16_t x() const {
        return m_x;
    }
    [[nodiscard]] constexpr std::uint16_t y() const {
        return m_y;
    }

    constexpr std::variant<std::monostate, Error> setX(std::uint16_t x);
    constexpr std::variant<std::monostate, Error> setY(std::uint16_t y);

    constexpr bool operator==(const StickInput &other) const {
        return m_x == other.m_x && m_y == other.m_y;
    }
    constexpr bool operator!=(const StickInput &other) const {
        return !(*this == other);
    }
};

constexpr StickInput::StickInput(const std::uint16_t x, const std::uint16_t y) : m_x{x}, m_y{y} {}

constexpr std::variant<StickInput, StickInput::Error> StickInput::create(const std::uint16_t x,
        const std::uint16_t y) {
    if (x > kMaxAxis || y > kMaxAxis) {
        return Error::InvalidStickInput;
    }
    return StickInput{x, y};
}

constexpr std::variant<StickInput, StickInput::Error> StickInput::fromByte(
        const std::uint8_t byte) {
    return create(static_cast<std::uint16_t>((byte & 0xF0) >> 4),
            static_cast<std::uint16_t>(byte & 0x0F));
}

constexpr bool StickInput::isImpossible(const header::Controller controller) const {
    constexpr std::array<std::array<std::uint16_t, 2>, 44> kIllegalStickInputs{{
            // These inputs are illegal for GCN, CCP, and Nunchuk (24 total)
            {0, 14},
            {0, 13},
            {0, 12},
            {0, 0},
            {0, 1},
            {0, 2},
            {1, 14},
            {1, 13},
            {1, 0},
            {1, 1},
            {2, 14},
            {2, 0},
            {14, 14},
            {14, 13},
            {14, 12},
            {14, 0},
            {14, 1},
            {14, 2},
            {13, 14},
            {13, 13},
            {13, 0},
            {13, 1},
            {12, 14},
            {12, 0},
            // Illegal stick inputs for specifically GCN/CCP (additional 20)
            {0, 11},
            {1, 12},
            {2, 13},
            {3, 14},
            {4, 14},
            {10, 14},
            {11, 14},
            {11, 13},
            {11, 0},
            {12, 13},
            {12, 12},
            {12, 1},
            {13, 12},
            {13, 11},
            {13, 2},
            {14, 11},
            {14, 10},
            {14, 9},
            {14, 4},
            {14, 3},
    }};

    std::size_t illegalCount{};
    switch (controller) {
    case header::Controller::Nunchuk:
        illegalCount = 24;
        break;
    case header::Controller::Classic:
    case header::Controller::GameCube:
        illegalCount = kIllegalStickInputs.size();
        break;
    case header::Controller::WiiWheel:
        return false;
    }

    for (std::size_t i{}; i < illegalCount; ++i) {
        if (kIllegalStickInputs[i][0] == m_x && kIllegalStickInputs[i][1] == m_y) {
            return true;
        }
    }
    return false;
}

constexpr std::variant<std::monostate, StickInput::Error> StickInput::setX(const std::uint16_t x) {
    if (x > kMaxAxis) {
        return Error::InvalidStickInput;
    }
    m_x = x;
    return {};
}

constexpr std::variant<std::monostate, StickInput::Error> StickInput::setY(const std::uint16_t y) {
    if (y > kMaxAxis) {
        return Error::InvalidStickInput;
    }
    m_y = y;
    return {};
}

} // namespace rkg::input

#endif // RKG_STICK_INPUT_HPP
