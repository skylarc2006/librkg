#include "test_footer.hpp"
#include "test_helpers.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <rkg/footer/FooterType.hpp>
#include <rkg/footer/ctgp/CTGPFooter.hpp>
#include <rkg/footer/sp/SPFooter.hpp>
#include <variant>

using namespace rkg;
using namespace rkg::footer;

template <std::size_t N>
static void printHex(const std::array<std::uint8_t, N> &bytes) {
    const char previousFill{std::cout.fill()};
    std::cout << std::hex << std::uppercase << std::setfill('0');
    for (const std::uint8_t byte : bytes) {
        std::cout << std::setw(2) << static_cast<unsigned int>(byte);
    }
    std::cout << std::dec << std::nouppercase << std::setfill(previousFill) << '\n';
}

static std::array<std::uint8_t, 8> bigEndian(const std::uint64_t value) {
    std::array<std::uint8_t, 8> bytes{};
    for (std::size_t i{}; i < bytes.size(); ++i) {
        bytes[i] = static_cast<std::uint8_t>(value >> (56 - i * 8));
    }
    return bytes;
}

static void testCtgpMetadata() {
    const auto rkgData{readBytes(ghostPath("JC_LC_Compressed.rkg"))};
    const auto footer{std::get<ctgp::CTGPFooter>(ctgp::CTGPFooter::createFromBytes(rkgData))};

    constexpr std::array<std::uint8_t, 0x14> kTrackSha1{0x1A, 0xE1, 0xA7, 0xD8, 0x94, 0x96, 0x0B,
            0x38, 0xE0, 0x9E, 0x74, 0x94, 0x37, 0x33, 0x78, 0xD8, 0x73, 0x05, 0xA1, 0x63};
    assert(footer.trackSha1() == kTrackSha1);
    constexpr std::array<std::uint8_t, 8> kPlayerId{0xFD, 0x31, 0x97, 0xB0, 0x7D, 0x9D, 0x2B, 0x84};
    assert(bigEndian(footer.playerId()) == kPlayerId);
    assert(footer.shroomstrat() == std::get<Shroomstrat>(Shroomstrat::create(1, 1, 1, 3)));
    assert(footer.shroomstrat().shroom1Usage() == 1 && footer.shroomstrat().shroom2Usage() == 1 &&
            footer.shroomstrat().shroom3Usage() == 1);
}

static void printCtgpMetadata() {
    const auto rkgData{readBytes(ghostPath("poland.rkg"))};
    const auto footer{std::get<ctgp::CTGPFooter>(ctgp::CTGPFooter::createFromBytes(rkgData))};

    std::cout << std::boolalpha;
    std::cout << "Track SHA1: ";
    printHex(footer.trackSha1());
    std::cout << "Ghost SHA1: ";
    printHex(footer.ghostSha1());
    std::cout << "Player ID: ";
    printHex(bigEndian(footer.playerId()));

    std::cout << "Exact finish time: " << footer.exactFinishTime() << '\n';
    std::cout << "CORE version: " << footer.coreVersion() << '\n';
    std::cout << "Possible CTGP release versions: ";
    if (footer.possibleReleaseVersions()) {
        for (const auto &version : *footer.possibleReleaseVersions()) {
            std::cout << version << ", ";
        }
        std::cout << '\n';
    } else {
        std::cout << "Unknown\n";
    }
    std::cout << '\n';

    const auto lapTimes{footer.exactLapTimes()};
    for (std::size_t i{}; i < lapTimes.size(); ++i) {
        std::cout << "Lap " << i + 1 << ": " << lapTimes[i] << '\n';
    }
    std::cout << '\n';

    std::cout << "RTC Race Begin: " << footer.rtcRaceBegins() << '\n';
    std::cout << "RTC Race End: " << footer.rtcRaceEnd() << '\n';
    std::cout << "RTC Time Paused: " << footer.rtcTimePaused().count() << "ms\n";
    std::cout << "List of pause times: [\n";
    for (const auto &time : footer.pauseTimes()) {
        std::cout << "  " << time << ",\n";
    }
    std::cout << "]\n";

    if (footer.myStuffEnabled()) {
        std::cout << "\nMy Stuff enabled? " << *footer.myStuffEnabled() << '\n';
    }
    if (footer.myStuffUsed()) {
        std::cout << "My Stuff used? " << *footer.myStuffUsed() << '\n';
    }
    if (footer.usbGameCubeEnabled()) {
        std::cout << "USB Gamecube enabled? " << *footer.usbGameCubeEnabled() << '\n';
    }
    if (footer.discRegion()) {
        std::cout << "Disc region: " << *footer.discRegion() << '\n';
    }
    if (footer.antiTasDeliberatelyDisabled()) {
        std::cout << "Anti-TAS deliberately disabled? " << *footer.antiTasDeliberatelyDisabled()
                  << '\n';
    }
    if (footer.finalLapDubiousIntersection()) {
        std::cout << "Final lap dubious intersection? " << *footer.finalLapDubiousIntersection()
                  << '\n';
    }
    if (const auto intersections{footer.lapSplitDubiousIntersections()}) {
        std::cout << "\nAll lap dubious intersection bools: [";
        for (std::size_t i{}; i < intersections->size(); ++i) {
            std::cout << (i > 0 ? ", " : "") << (*intersections)[i];
        }
        std::cout << "]\n";
    }

    std::cout << "\nShroomstrat: " << footer.shroomstrat() << '\n';
    std::cout << "Category: " << footer.category() << '\n';
    std::cout << "Cannoned? " << footer.cannoned() << '\n';
    std::cout << "Went OOB? " << footer.wentOob() << '\n';
    std::cout << "Slowdown suspected? " << footer.potentialSlowdown() << '\n';
    std::cout << "Rapidfire suspected? " << footer.potentialRapidfire() << '\n';
    std::cout << "Suspicious ghost? " << footer.potentiallyCheatedGhost() << '\n';
    std::cout << "Has Mii data replaced? " << footer.hasMiiDataReplaced() << '\n';
    std::cout << "Has Mii name replaced? " << footer.hasNameReplaced() << '\n';
    std::cout << "Respawns? " << footer.respawns() << '\n';
    std::cout << "CTGP metadata version: " << static_cast<unsigned int>(footer.footerVersion())
              << '\n';
    std::cout << std::noboolalpha;
}

static void testExactFinishTime() {
    const auto rkgData{readBytes(ghostPath("00m58s6479888 David .rkg"))};
    const auto footer{std::get<ctgp::CTGPFooter>(ctgp::CTGPFooter::createFromBytes(rkgData))};

    assert(footer.exactFinishTime().totalPicoseconds() == 58'647'988'872'949);
    assert(footer.exactLapTimes()[0].totalPicoseconds() == 19'607'006'953'895);
    assert(footer.exactLapTimes()[1].totalPicoseconds() == 19'623'577'742'219);
    assert(footer.exactLapTimes()[2].totalPicoseconds() == 19'417'404'176'835);
    assert(std::get<ctgp::ExactInGameTime>(footer.exactLapTime(2)).totalPicoseconds() ==
            19'417'404'176'835);
    assert(std::holds_alternative<ctgp::CTGPFooter::Error>(footer.exactLapTime(3)));
}

static void testExactInGameTime() {
    const ctgp::ExactInGameTime time{1, 30, 500'000'000'000};
    assert(time.totalPicoseconds() == 90'500'000'000'000);
    assert(ctgp::ExactInGameTime::fromPicoseconds(-5).totalPicoseconds() == 0);
    assert((time + time).totalPicoseconds() == 181'000'000'000'000);
}

static void testCtgpVersion() {
    // Unambiguous mapping
    constexpr std::array<std::uint8_t, 4> kUnambiguous{0x01, 0x03, 0x01, 0x42};
    assert(ctgp::CTGPVersion::releaseVersionsFromBytes(kUnambiguous)->size() == 1);
    // Ambiguous mapping: multiple releases share this CORE version
    constexpr std::array<std::uint8_t, 4> kAmbiguous{0x01, 0x03, 0x01, 0x50};
    assert(ctgp::CTGPVersion::releaseVersionsFromBytes(kAmbiguous)->size() == 3);
    constexpr std::array<std::uint8_t, 4> kUnknown{0xFF, 0xFF, 0xFF, 0xFF};
    assert(!ctgp::CTGPVersion::releaseVersionsFromBytes(kUnknown));

    constexpr std::array<std::uint8_t, 4> kCore{0x01, 0x03, 0x04, 0x10};
    const auto core{std::get<ctgp::CTGPVersion>(ctgp::CTGPVersion::coreFromBytes(kCore))};
    assert(toString(core) == "1.03.0410");
    assert(core.toCoreBytes() == kCore);
    assert(std::holds_alternative<ctgp::CTGPVersion::Error>(
            ctgp::CTGPVersion::coreFromBytes(kUnknown)));
    assert(toString(ctgp::CTGPVersion{1, 3, 1066, 9}) == "1.03.1066-9");
}

static void testCategory() {
    assert(std::get<ctgp::Category>(ctgp::categoryFromBytes(0x00, 0)) == ctgp::Category::Normal);
    assert(std::get<ctgp::Category>(ctgp::categoryFromBytes(0x00, 1)) == ctgp::Category::Shortcut);
    assert(std::get<ctgp::Category>(ctgp::categoryFromBytes(0x01, 0)) == ctgp::Category::Glitch);
    assert(std::holds_alternative<ctgp::CategoryError>(ctgp::categoryFromBytes(0xFF, 0)));
    assert((ctgp::toBytes(ctgp::Category::Glitch200ccTAS) ==
            std::pair<std::uint8_t, std::uint8_t>{0x17, 0x00}));
    assert(toString(ctgp::Category::NoShortcut200ccTAS) == "No Shortcut (200cc) (TAS)");
}

static void printSpFooter() {
    const auto footer{std::get<sp::SPFooter>(
            sp::SPFooter::createFromBytes(readBytes(ghostPath("mc_glitch_sp.rkg"))))};

    std::cout << std::boolalpha;
    std::cout << "SP footer version: " << footer.footerVersion() << '\n';
    std::cout << "Possible MKW-SP release versions: ";
    if (footer.possibleSpVersions()) {
        for (const auto &version : *footer.possibleSpVersions()) {
            std::cout << version << ", ";
        }
        std::cout << '\n';
    } else {
        std::cout << "Unknown\n";
    }

    std::cout << "Track SHA1: ";
    printHex(footer.trackSha1());

    const auto lapTimes{footer.exactLapTimes()};
    for (std::size_t i{}; i < lapTimes.size(); ++i) {
        std::cout << "Lap " << i + 1 << ": " << lapTimes[i] << '\n';
    }
    std::cout << "Total: " << footer.exactFinishTime() << '\n';
    std::cout << "Has speed mod? " << footer.is200cc() << '\n';
    std::cout << "Has ultra shortcut? " << footer.hasUltraShortcut() << '\n';
    std::cout << "Has horizontal wall glitch? " << footer.hasHorizontalWallGlitch() << '\n';
    std::cout << "Has wallride? " << footer.hasWallride() << '\n';
    if (footer.shroomstrat()) {
        std::cout << "Shroomstrat: " << *footer.shroomstrat() << '\n';
    }
    if (footer.isVanillaModeEnabled()) {
        std::cout << "Vanilla mode enabled? " << *footer.isVanillaModeEnabled() << '\n';
    }
    if (footer.hasSimplifiedControls()) {
        std::cout << "Has simplified controls? " << *footer.hasSimplifiedControls() << '\n';
    }
    if (footer.setInMirror()) {
        std::cout << "Set in mirror mode? " << *footer.setInMirror() << '\n';
    }
    std::cout << std::noboolalpha;
}

static void testSpVersion() {
    assert(sp::SPVersion::fromFooterVersion(0)->size() == 1);
    assert(sp::SPVersion::fromFooterVersion(1)->size() == 3);
    assert(!sp::SPVersion::fromFooterVersion(99));
    assert((*sp::SPVersion::fromFooterVersion(0))[0].toFooterVersion() == 0);
    assert((*sp::SPVersion::fromFooterVersion(5))[0].toFooterVersion() == 4);
}

void testFooter() {
    testCtgpMetadata();
    printCtgpMetadata();
    testExactFinishTime();
    testExactInGameTime();
    testCtgpVersion();
    testCategory();
    printSpFooter();
    testSpVersion();
}
