#ifndef RKG_TRANSMISSION_HPP
#define RKG_TRANSMISSION_HPP

#include <ostream>
#include <string_view>

namespace rkg::header::combo {

/// @brief Whether a vehicle uses inside or outside drift.
enum class Transmission {
    Inside,
    Outside,
};

[[nodiscard]] constexpr std::string_view toString(const Transmission transmission) {
    switch (transmission) {
    case Transmission::Inside:
        return "Inside Drift";
    case Transmission::Outside:
        return "Outside Drift";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const Transmission transmission) {
    return out << toString(transmission);
}

} // namespace rkg::header::combo

#endif // RKG_TRANSMISSION_HPP
