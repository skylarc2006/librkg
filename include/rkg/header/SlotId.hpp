#ifndef RKG_SLOT_ID_HPP
#define RKG_SLOT_ID_HPP

#include <cstdint>
#include <ostream>
#include <string_view>
#include <variant>

namespace rkg::header {

enum class SlotId {
    MarioCircuit = 0x00,
    MooMooMeadows = 0x01,
    MushroomGorge = 0x02,
    GrumbleVolcano = 0x03,
    ToadsFactory = 0x04,
    CoconutMall = 0x05,
    DKSummit = 0x06,
    WariosGoldMine = 0x07,
    LuigiCircuit = 0x08,
    DaisyCircuit = 0x09,
    MoonviewHighway = 0x0A,
    MapleTreeway = 0x0B,
    BowsersCastle = 0x0C,
    RainbowRoad = 0x0D,
    DryDryRuins = 0x0E,
    KoopaCape = 0x0F,
    GCNPeachBeach = 0x10,
    GCNMarioCircuit = 0x11,
    GCNWaluigiStadium = 0x12,
    GCNDKMountain = 0x13,
    DSYoshiFalls = 0x14,
    DSDesertHills = 0x15,
    DSPeachGardens = 0x16,
    DSDelfinoSquare = 0x17,
    SNESMarioCircuit3 = 0x18,
    SNESGhostValley2 = 0x19,
    N64MarioRaceway = 0x1A,
    N64SherbetLand = 0x1B,
    N64BowsersCastle = 0x1C,
    N64DKsJungleParkway = 0x1D,
    GBABowserCastle3 = 0x1E,
    GBAShyGuyBeach = 0x1F,
    DelfinoPier = 0x20,
    BlockPlaza = 0x21,
    ChainChompRoulette = 0x22,
    FunkyStadium = 0x23,
    ThwompDesert = 0x24,
    GCNCookieLand = 0x25,
    DSTwilightHouse = 0x26,
    SNESBattleCourse4 = 0x27,
    GBABattleCourse3 = 0x28,
    N64Skyscraper = 0x29,
    GalaxyColosseum = 0x36,
    WinDemo = 0x37,
    LoseDemo = 0x38,
    DrawDemo = 0x39,
    EndingDemo = 0x3A,
};

enum class SlotIdError {
    NonexistentSlotId,
};

[[nodiscard]] constexpr std::uint8_t toByte(const SlotId slotId) {
    return static_cast<std::uint8_t>(slotId);
}

/// @brief Converts a raw slot ID into a SlotId.
[[nodiscard]] constexpr std::variant<SlotId, SlotIdError> slotIdFromByte(const std::uint8_t byte) {
    if (byte <= toByte(SlotId::N64Skyscraper) ||
            (byte >= toByte(SlotId::GalaxyColosseum) && byte <= toByte(SlotId::EndingDemo))) {
        return static_cast<SlotId>(byte);
    }
    return SlotIdError::NonexistentSlotId;
}

[[nodiscard]] constexpr std::string_view toString(const SlotId slotId) {
    switch (slotId) {
    case SlotId::MarioCircuit:
        return "Mario Circuit";
    case SlotId::MooMooMeadows:
        return "Moo Moo Meadows";
    case SlotId::MushroomGorge:
        return "Mushroom Gorge";
    case SlotId::GrumbleVolcano:
        return "Grumble Volcano";
    case SlotId::ToadsFactory:
        return "Toad's Factory";
    case SlotId::CoconutMall:
        return "Coconut Mall";
    case SlotId::DKSummit:
        return "DK Summit";
    case SlotId::WariosGoldMine:
        return "Wario's Gold Mine";
    case SlotId::LuigiCircuit:
        return "Luigi Circuit";
    case SlotId::DaisyCircuit:
        return "Daisy Circuit";
    case SlotId::MoonviewHighway:
        return "Moonview Highway";
    case SlotId::MapleTreeway:
        return "Maple Treeway";
    case SlotId::BowsersCastle:
        return "Bowser's Castle";
    case SlotId::RainbowRoad:
        return "Rainbow Road";
    case SlotId::DryDryRuins:
        return "Dry Dry Ruins";
    case SlotId::KoopaCape:
        return "Koopa Cape";
    case SlotId::GCNPeachBeach:
        return "GCN Peach Beach";
    case SlotId::GCNMarioCircuit:
        return "GCN Mario Circuit";
    case SlotId::GCNWaluigiStadium:
        return "GCN Waluigi Stadium";
    case SlotId::GCNDKMountain:
        return "GCN DK Mountain";
    case SlotId::DSYoshiFalls:
        return "DS Yoshi Falls";
    case SlotId::DSDesertHills:
        return "DS Desert Hills";
    case SlotId::DSPeachGardens:
        return "DS Peach Gardens";
    case SlotId::DSDelfinoSquare:
        return "DS Delfino Square";
    case SlotId::SNESMarioCircuit3:
        return "SNES Mario Circuit 3";
    case SlotId::SNESGhostValley2:
        return "SNES Ghost Valley 2";
    case SlotId::N64MarioRaceway:
        return "N64 Mario Raceway";
    case SlotId::N64SherbetLand:
        return "N64 Sherbet Land";
    case SlotId::N64BowsersCastle:
        return "N64 Bowser's Castle";
    case SlotId::N64DKsJungleParkway:
        return "N64 DK Jungle Parkway";
    case SlotId::GBABowserCastle3:
        return "GBA Bowser Castle 3";
    case SlotId::GBAShyGuyBeach:
        return "GBA Shy Guy Beach";
    case SlotId::DelfinoPier:
        return "Delfino Pier";
    case SlotId::BlockPlaza:
        return "Block Plaza";
    case SlotId::ChainChompRoulette:
        return "Chain Chomp Wheel";
    case SlotId::FunkyStadium:
        return "Funky Stadium";
    case SlotId::ThwompDesert:
        return "Thwomp Desert";
    case SlotId::GCNCookieLand:
        return "GCN Cookie Land";
    case SlotId::DSTwilightHouse:
        return "DS Twilight House";
    case SlotId::SNESBattleCourse4:
        return "SNES Battle Course 4";
    case SlotId::GBABattleCourse3:
        return "GBA Battle Course 3";
    case SlotId::N64Skyscraper:
        return "N64 Skyscraper";
    case SlotId::GalaxyColosseum:
        return "Galaxy Colosseum";
    case SlotId::WinDemo:
        return "Winner Demo";
    case SlotId::LoseDemo:
        return "Loser Demo";
    case SlotId::DrawDemo:
        return "Draw Demo";
    case SlotId::EndingDemo:
        return "Credits";
    }
    return "";
}

inline std::ostream &operator<<(std::ostream &out, const SlotId slotId) {
    return out << toString(slotId);
}

} // namespace rkg::header

#endif // RKG_SLOT_ID_HPP
