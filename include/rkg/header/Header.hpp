#ifndef RKG_HEADER_HPP
#define RKG_HEADER_HPP

#include <array>
#include <cstdint>
#include <filesystem>
#include <rkg/ByteSpan.hpp>
#include <rkg/header/Controller.hpp>
#include <rkg/header/Date.hpp>
#include <rkg/header/DriftType.hpp>
#include <rkg/header/GhostType.hpp>
#include <rkg/header/InGameTime.hpp>
#include <rkg/header/SlotId.hpp>
#include <rkg/header/combo/Combo.hpp>
#include <rkg/header/location/Location.hpp>
#include <rkg/header/mii/Mii.hpp>
#include <variant>
#include <vector>

namespace rkg::header {

/// @brief A class representing the 136-byte (0x88) header of a Mario Kart Wii RKG ghost file.
///
/// The layout is documented at https://wiki.tockdom.com/wiki/RKG_(File_Format)#File_Header.
class Header {
public:
    enum class ErrorKind {
        /// @brief The data does not begin with the "RKGD" magic
        NotRKGD,
        /// @brief The data is not exactly 0x88 bytes long
        NotCorrectSize,
        /// @brief A lap split index was out of bounds for the recorded lap count
        LapSplitIndexError,
        /// @brief A file I/O operation failed
        IOError,
        /// @brief The data is malformed
        MalformedData,
    };

    using Error = std::variant<ErrorKind, SlotIdError, combo::Combo::Error, Date::Error,
            ControllerError, GhostTypeError, mii::Mii::Error>;

    static constexpr std::size_t kSize{0x88};
    static constexpr std::size_t kMaxLapCount{11};

private:
    InGameTime m_finishTime{};
    SlotId m_slotId{SlotId::LuigiCircuit};
    combo::Combo m_combo{std::get<combo::Combo>(
            combo::Combo::create(combo::Character::Mario, combo::Vehicle::StandardKartM))};
    Date m_dateSet{std::get<Date>(Date::create(2010, 1, 1))};
    Controller m_controller{Controller::GameCube};
    bool m_compressed{false};
    GhostType m_ghostType{GhostType::PlayerBest};
    DriftType m_driftType{DriftType::Manual};
    std::uint16_t m_decompressedInputDataLength{};
    std::uint16_t m_lapCount{3};
    /// @brief Only the first lapCount() entries are meaningful
    std::array<InGameTime, kMaxLapCount> m_lapSplitTimes{};
    location::Location m_location{};
    mii::Mii m_mii{};

public:
    /// @brief Constructs a 3 lap Luigi Circuit header with a default Mii and zeroed times
    Header() = default;

    Header(InGameTime finishTime, SlotId slotId, combo::Combo combo, Date dateSet,
            Controller controller, GhostType ghostType, DriftType driftType, std::uint16_t lapCount,
            const std::array<InGameTime, kMaxLapCount> &lapSplitTimes, location::Location location,
            mii::Mii mii);

    /// @brief Parses a header from the first 0x88 bytes of an RKG file
    [[nodiscard]] static std::variant<Header, Error> createFromFile(
            const std::filesystem::path &path);

    /// @brief Parses a header from exactly 0x88 bytes
    [[nodiscard]] static std::variant<Header, Error> createFromBytes(ByteSpan bytes);

    /// @brief Returns the raw 136-byte header computed from the current field values
    [[nodiscard]] std::array<std::uint8_t, kSize> rawData() const;

    /// @brief Returns the raw header with the given input data compression flag and decompressed
    /// input data length instead of the stored ones
    [[nodiscard]] std::array<std::uint8_t, kSize> rawData(bool compressed,
            std::uint16_t decompressedInputDataLength) const;

    [[nodiscard]] InGameTime finishTime() const {
        return m_finishTime;
    }
    void setFinishTime(const InGameTime finishTime) {
        m_finishTime = finishTime;
    }

    [[nodiscard]] SlotId slotId() const {
        return m_slotId;
    }
    void setSlotId(const SlotId slotId) {
        m_slotId = slotId;
    }

    [[nodiscard]] const combo::Combo &combo() const {
        return m_combo;
    }
    void setCombo(const combo::Combo combo) {
        m_combo = combo;
    }

    [[nodiscard]] const Date &dateSet() const {
        return m_dateSet;
    }
    void setDateSet(const Date dateSet) {
        m_dateSet = dateSet;
    }

    [[nodiscard]] Controller controller() const {
        return m_controller;
    }
    void setController(const Controller controller) {
        m_controller = controller;
    }

    /// @brief Returns whether the ghost's input data is Yaz1 compressed
    [[nodiscard]] bool isCompressed() const {
        return m_compressed;
    }
    void setCompressed(const bool compressed) {
        m_compressed = compressed;
    }

    [[nodiscard]] GhostType ghostType() const {
        return m_ghostType;
    }
    void setGhostType(const GhostType ghostType) {
        m_ghostType = ghostType;
    }

    [[nodiscard]] DriftType driftType() const {
        return m_driftType;
    }
    void setDriftType(const DriftType driftType) {
        m_driftType = driftType;
    }
    [[nodiscard]] bool isAutomaticDrift() const {
        return m_driftType == DriftType::Automatic;
    }
    void setAutomaticDrift(const bool automaticDrift) {
        m_driftType = automaticDrift ? DriftType::Automatic : DriftType::Manual;
    }

    /// @brief Returns the byte length of the input data after decompression
    [[nodiscard]] std::uint16_t decompressedInputDataLength() const {
        return m_decompressedInputDataLength;
    }
    void setDecompressedInputDataLength(const std::uint16_t length) {
        m_decompressedInputDataLength = length;
    }

    [[nodiscard]] std::uint16_t lapCount() const {
        return m_lapCount;
    }

    /// @brief Returns the valid lap split times (as many as lapCount(), up to 11)
    [[nodiscard]] std::vector<InGameTime> lapSplitTimes() const;

    /// @brief Returns the lap split time at the given zero-based index
    [[nodiscard]] std::variant<InGameTime, Error> lapSplitTime(std::size_t index) const;

    /// @brief Sets the lap split time at the given zero-based index. Does nothing if the index is
    /// not less than lapCount()
    void setLapSplitTime(std::size_t index, InGameTime lapSplitTime);

    [[nodiscard]] location::Location location() const {
        return m_location;
    }
    void setLocation(const location::Location location) {
        m_location = location;
    }

    [[nodiscard]] const mii::Mii &mii() const {
        return m_mii;
    }
    [[nodiscard]] mii::Mii &mii() {
        return m_mii;
    }
    void setMii(mii::Mii mii) {
        m_mii = std::move(mii);
    }

    /// @brief Returns the CRC-16 of the embedded Mii data, computed from the current Mii
    [[nodiscard]] std::uint16_t miiCrc16() const;
};

} // namespace rkg::header

#endif // RKG_HEADER_HPP
