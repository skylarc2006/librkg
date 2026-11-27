#include "test_header_enums.hpp"
#include <cassert>
#include <rkg/header/Controller.hpp>
#include <rkg/header/GhostType.hpp>
#include <rkg/header/SlotId.hpp>
#include <variant>

using namespace rkg::header;

static void testSlotId() {
    assert(static_cast<int>(SlotId::LuigiCircuit) == 0x08);
    assert(static_cast<int>(SlotId::MooMooMeadows) == 0x01);
    assert(static_cast<int>(SlotId::MushroomGorge) == 0x02);
    assert(static_cast<int>(SlotId::ToadsFactory) == 0x04);

    assert(static_cast<int>(SlotId::MarioCircuit) == 0x00);
    assert(static_cast<int>(SlotId::CoconutMall) == 0x05);
    assert(static_cast<int>(SlotId::DKSummit) == 0x06);
    assert(static_cast<int>(SlotId::WariosGoldMine) == 0x07);

    assert(static_cast<int>(SlotId::DaisyCircuit) == 0x09);
    assert(static_cast<int>(SlotId::KoopaCape) == 0x0F);
    assert(static_cast<int>(SlotId::MapleTreeway) == 0x0B);
    assert(static_cast<int>(SlotId::GrumbleVolcano) == 0x03);

    assert(static_cast<int>(SlotId::DryDryRuins) == 0x0E);
    assert(static_cast<int>(SlotId::MoonviewHighway) == 0x0A);
    assert(static_cast<int>(SlotId::BowsersCastle) == 0x0C);
    assert(static_cast<int>(SlotId::RainbowRoad) == 0x0D);

    assert(static_cast<int>(SlotId::GCNPeachBeach) == 0x10);
    assert(static_cast<int>(SlotId::DSYoshiFalls) == 0x14);
    assert(static_cast<int>(SlotId::SNESGhostValley2) == 0x19);
    assert(static_cast<int>(SlotId::N64MarioRaceway) == 0x1A);

    assert(static_cast<int>(SlotId::N64SherbetLand) == 0x1B);
    assert(static_cast<int>(SlotId::GBAShyGuyBeach) == 0x1F);
    assert(static_cast<int>(SlotId::DSDelfinoSquare) == 0x17);
    assert(static_cast<int>(SlotId::GCNWaluigiStadium) == 0x12);

    assert(static_cast<int>(SlotId::DSDesertHills) == 0x15);
    assert(static_cast<int>(SlotId::GBABowserCastle3) == 0x1E);
    assert(static_cast<int>(SlotId::N64DKsJungleParkway) == 0x1D);
    assert(static_cast<int>(SlotId::GCNMarioCircuit) == 0x11);

    assert(static_cast<int>(SlotId::SNESMarioCircuit3) == 0x18);
    assert(static_cast<int>(SlotId::DSPeachGardens) == 0x16);
    assert(static_cast<int>(SlotId::GCNDKMountain) == 0x13);
    assert(static_cast<int>(SlotId::N64BowsersCastle) == 0x1C);

    assert(static_cast<int>(SlotId::BlockPlaza) == 0x21);
    assert(static_cast<int>(SlotId::DelfinoPier) == 0x20);
    assert(static_cast<int>(SlotId::FunkyStadium) == 0x23);
    assert(static_cast<int>(SlotId::ChainChompRoulette) == 0x22);
    assert(static_cast<int>(SlotId::ThwompDesert) == 0x24);

    assert(static_cast<int>(SlotId::SNESBattleCourse4) == 0x27);
    assert(static_cast<int>(SlotId::GBABattleCourse3) == 0x28);
    assert(static_cast<int>(SlotId::N64Skyscraper) == 0x29);
    assert(static_cast<int>(SlotId::GCNCookieLand) == 0x25);
    assert(static_cast<int>(SlotId::DSTwilightHouse) == 0x26);

    assert(static_cast<int>(SlotId::GalaxyColosseum) == 0x36);
    assert(static_cast<int>(SlotId::WinDemo) == 0x37);
    assert(static_cast<int>(SlotId::LoseDemo) == 0x38);
    assert(static_cast<int>(SlotId::DrawDemo) == 0x39);
    assert(static_cast<int>(SlotId::EndingDemo) == 0x3A);
}

static void testSlotIdConversions() {
    assert(std::get<SlotId>(slotIdFromByte(toByte(SlotId::LuigiCircuit))) == SlotId::LuigiCircuit);

    assert(toByte(SlotId::MarioCircuit) == 0x00);
    assert(std::get<SlotId>(slotIdFromByte(0x00)) == SlotId::MarioCircuit);

    assert(toByte(SlotId::GalaxyColosseum) == 0x36);
    assert(std::get<SlotId>(slotIdFromByte(0x36)) == SlotId::GalaxyColosseum);

    for (const SlotId slot : {SlotId::BlockPlaza, SlotId::DelfinoPier, SlotId::FunkyStadium,
                 SlotId::ChainChompRoulette, SlotId::ThwompDesert}) {
        assert(std::get<SlotId>(slotIdFromByte(toByte(slot))) == slot);
    }

    assert(std::get<SlotIdError>(slotIdFromByte(0xFF)) == SlotIdError::NonexistentSlotId);
    assert(std::holds_alternative<SlotIdError>(slotIdFromByte(0x99)));
    assert(std::holds_alternative<SlotIdError>(slotIdFromByte(0x2A)));
    assert(std::holds_alternative<SlotIdError>(slotIdFromByte(0x35)));
    assert(std::holds_alternative<SlotIdError>(slotIdFromByte(0x3B)));
}

static void testSlotIdDisplay() {
    assert(toString(SlotId::LuigiCircuit) == "Luigi Circuit");
    assert(toString(SlotId::MapleTreeway) == "Maple Treeway");
    assert(toString(SlotId::GCNDKMountain) == "GCN DK Mountain");
    assert(toString(SlotId::GalaxyColosseum) == "Galaxy Colosseum");
}

static void testController() {
    const std::pair<std::uint8_t, Controller> controllers[]{{0, Controller::WiiWheel},
            {1, Controller::Nunchuk}, {2, Controller::Classic}, {3, Controller::GameCube}};
    for (const auto &[byte, controller] : controllers) {
        assert(toByte(controller) == byte);
        assert(std::get<Controller>(controllerFromByte(byte)) == controller);
    }

    assert(std::holds_alternative<ControllerError>(controllerFromByte(4)));
    assert(std::holds_alternative<ControllerError>(controllerFromByte(255)));

    assert(toString(Controller::WiiWheel) == "Wii Wheel");
    assert(toString(Controller::Nunchuk) == "Nunchuk");
    assert(toString(Controller::Classic) == "Classic");
    assert(toString(Controller::GameCube) == "Gamecube");
}

static void testGhostType() {
    assert(toByte(GhostType::PlayerBest) == 0x01);
    assert(std::get<GhostType>(ghostTypeFromByte(0x01)) == GhostType::PlayerBest);

    assert(toByte(GhostType::ExpertStaff) == 0x26);
    assert(std::get<GhostType>(ghostTypeFromByte(0x26)) == GhostType::ExpertStaff);

    // Friend1 = 0x07, Friend30 = 0x24
    assert(toByte(GhostType::Friend1) == 0x07);
    assert(std::get<GhostType>(ghostTypeFromByte(0x07)) == GhostType::Friend1);
    assert(toByte(GhostType::Friend30) == 0x24);
    assert(std::get<GhostType>(ghostTypeFromByte(0x24)) == GhostType::Friend30);

    assert(std::get<GhostTypeError>(ghostTypeFromByte(0x00)) ==
            GhostTypeError::NonexistentGhostType);
    assert(std::holds_alternative<GhostTypeError>(ghostTypeFromByte(0x27)));
    assert(std::holds_alternative<GhostTypeError>(ghostTypeFromByte(0xFF)));

    assert(friendGhostType(23) == GhostType::Friend23);
    assert(!friendGhostType(0));
    assert(!friendGhostType(31));
    assert(friendNumber(GhostType::Friend23) == 23);
    assert(!friendNumber(GhostType::Rival));

    assert(toString(GhostType::PlayerBest) == "Player's best time");
    assert(toString(GhostType::Friend7) == "Friend ghost #7");
    assert(toString(GhostType::ExpertStaff) == "Expert staff ghost");
}

void testHeaderEnums() {
    testSlotId();
    testSlotIdConversions();
    testSlotIdDisplay();
    testController();
    testGhostType();
}
