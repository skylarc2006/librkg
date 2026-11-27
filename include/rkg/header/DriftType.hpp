#ifndef RKG_DRIFT_TYPE_HPP
#define RKG_DRIFT_TYPE_HPP

#include <ostream>
#include <string_view>

namespace rkg::header {

enum class DriftType {
    Manual = 0x00,
    Automatic = 0x01,
};

[[nodiscard]] constexpr std::string_view toString(const DriftType driftType) {
    switch (driftType) {
    case DriftType::Manual:
        return "Manual";
    case DriftType::Automatic:
        return "Automatic";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const DriftType driftType) {
    return out << toString(driftType);
}

} // namespace rkg::header

#endif // RKG_DRIFT_TYPE_HPP
