// This requires a "ctgp_ghost_collection" folder inside test_ghosts.
// Available at https://drive.google.com/file/d/1g-aY0mcBcMq9Zse0dkQEmZqHxV_UhmXM/view?pli=1

#include "test_ghost_collection.hpp"
#include "test_helpers.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <rkg/Crc.hpp>
#include <rkg/Ghost.hpp>
#include <rkg/detail/Bits.hpp>
#include <sstream>
#include <variant>

using namespace rkg;
using namespace rkg::header;
using namespace rkg::header::mii;
using rkg::footer::FooterType;
using rkg::footer::ctgp::CTGPFooter;
using rkg::footer::ctgp::CTGPVersion;
using rkg::footer::ctgp::ExactInGameTime;
using rkg::footer::sp::SPFooter;
using rkg::footer::sp::SPVersion;
using rkg::input::CompressionMethod;
using rkg::input::ControllerInput;
using rkg::input::InputData;
using rkg::input::StickInput;

using Sink = std::ostringstream;

struct TempFiles {
    std::filesystem::path ghost;
    std::filesystem::path mii;
};

static void exerciseInGameTime(const InGameTime time, Sink &out) {
    out << time << time.totalMilliseconds();
    assert(InGameTime::fromBytes(time.toBytes()) == time);
    assert(std::get<InGameTime>(InGameTime::create(time.minutes(), time.seconds(),
                   time.milliseconds())) == time);
    assert(std::get<InGameTime>(
                   InGameTime::createFromTotalMilliseconds(time.totalMilliseconds())) == time);
    assert(time <= time && time >= time && !(time < time) && !(time > time) && !(time != time));

    InGameTime copy{time};
    assert(std::holds_alternative<std::monostate>(copy.setMinutes(time.minutes())));
    assert(std::holds_alternative<std::monostate>(copy.setSeconds(time.seconds())));
    assert(std::holds_alternative<std::monostate>(copy.setMilliseconds(time.milliseconds())));
    assert(copy == time);

    if (time.totalMilliseconds() * 2 <= InGameTime::kMaxTotalMilliseconds) {
        assert(time + time - time == time);
        copy += time;
        copy -= time;
        assert(copy == time);
    }
}

static void exerciseDate(const Date &date, Sink &out) {
    out << date;
    assert(std::get<Date>(Date::fromBytes(date.toBytes())) == date);
    assert(std::get<Date>(Date::create(date.year(), date.month(), date.day())) == date);
    assert(date.day() <= Date::daysInMonth(date.year(), date.month()));
    assert(date <= date && date >= date && !(date < date) && !(date > date) && !(date != date));
}

static void exerciseDateTime(const DateTime &dateTime, Sink &out) {
    out << dateTime << dateTime.unixTimestamp();
    assert(std::get<DateTime>(DateTime::create(dateTime.year(), dateTime.month(), dateTime.day(),
                   dateTime.hour(), dateTime.minute(), dateTime.second(), dateTime.nanosecond())) ==
            dateTime);
    assert(DateTime::fromUnixTimestamp(dateTime.unixTimestamp(), dateTime.nanosecond()) ==
            dateTime);

    const DateTime later{dateTime + std::chrono::seconds{1}};
    assert(later.secondsSince(dateTime) == 1);
    assert(later > dateTime && later >= dateTime && dateTime < later && dateTime <= later &&
            later != dateTime);
}

static void exerciseCombo(const combo::Combo &combo, Sink &out) {
    out << combo << combo.toString() << combo.character() << combo.vehicle()
        << combo.transmission();
    assert(combo.weightClass() == combo::weightClass(combo.character()));
    assert(combo.transmission() == combo::transmission(combo.vehicle()));
    assert(std::get<combo::Combo>(combo::Combo::fromBytes(combo.toBytes())) == combo);
    assert(std::get<combo::Combo>(combo::Combo::create(combo.character(), combo.vehicle())) ==
            combo);
    assert(!(combo != combo));
}

static void exerciseLocation(const location::Location &location, Sink &out) {
    const location::Subregion subregion{location.subregion()};
    out << location.country() << subregion << subregion.name() << +subregion.index();
    assert(!(location != location) && !(subregion != subregion));

    const std::uint8_t countryId{toByte(location.country())};
    const std::uint8_t subregionId{subregion.toByte()};
    const auto finder{location::LocationFinder::find(countryId, subregionId, location.version())};
    if (finder.kind() == location::LocationFinder::Kind::None) {
        assert(!finder.location());
    } else {
        assert(finder.location());
    }
    assert(location::Location::findExact(countryId, subregionId, location.version()) ==
            location.changeVersion(location.version()));
    out << location::Location::find(countryId, subregionId, std::nullopt).has_value();

    if (const auto parsed{location::Subregion::fromBytes(countryId, subregionId)};
            std::holds_alternative<location::Subregion>(parsed)) {
        assert(std::get<location::Subregion>(parsed) == subregion);
    }
    if (const auto parsed{location::Subregion::fromByte(subregion.country(), subregionId)};
            std::holds_alternative<location::Subregion>(parsed)) {
        assert(std::get<location::Subregion>(parsed) == subregion);
    }
    if (const auto found{location::Subregion::fromIndex(subregion.country(), subregion.index())}) {
        assert(*found == subregion);
    }
    assert(subregion.get<location::UnitedStatesSubregion>().has_value() ==
            (subregion.country() == location::Country::UnitedStates));
}

static void exerciseMiiParts(const Mii &mii) {
    const Birthday birthday{mii.birthday()};
    assert(std::get<Birthday>(Birthday::fromBytes(birthday.toBytes())) == birthday);
    assert(std::get<Birthday>(Birthday::create(birthday.month().value_or(0),
                   birthday.day().value_or(0))) == birthday);
    assert(!(birthday != birthday));

    const Build build{mii.build()};
    assert(std::get<Build>(Build::fromBytes(build.toBytes())) == build);
    assert(std::get<Build>(Build::create(build.height(), build.weight())) == build);
    assert(!(build != build));

    const Head head{mii.head()};
    assert(std::get<Head>(Head::fromBytes(head.toBytes())) == head);
    assert((Head{head.shape(), head.skinTone(), head.faceFeatures()}) == head);
    assert(!(head != head));

    const Hair hair{mii.hair()};
    assert(std::get<Hair>(Hair::fromBytes(hair.toBytes())) == hair);
    assert((Hair{hair.hairType(), hair.hairColor(), hair.isFlipped()}) == hair);
    assert(!(hair != hair));

    const Eyebrows eyebrows{mii.eyebrows()};
    assert(std::get<Eyebrows>(Eyebrows::fromBytes(eyebrows.toBytes())) == eyebrows);
    assert(std::get<Eyebrows>(Eyebrows::create(eyebrows.rotation(), eyebrows.size(), eyebrows.x(),
                   eyebrows.y(), eyebrows.eyebrowColor(), eyebrows.eyebrowType())) == eyebrows);
    assert(!(eyebrows != eyebrows));

    const Eyes eyes{mii.eyes()};
    assert(std::get<Eyes>(Eyes::fromBytes(eyes.toBytes())) == eyes);
    assert(std::get<Eyes>(Eyes::create(eyes.rotation(), eyes.size(), eyes.x(), eyes.y(),
                   eyes.eyeColor(), eyes.eyeType())) == eyes);
    assert(!(eyes != eyes));

    const Nose nose{mii.nose()};
    assert(std::get<Nose>(Nose::fromBytes(nose.toBytes())) == nose);
    assert(std::get<Nose>(Nose::create(nose.y(), nose.size(), nose.noseType())) == nose);
    assert(!(nose != nose));

    const Lips lips{mii.lips()};
    assert(std::get<Lips>(Lips::fromBytes(lips.toBytes())) == lips);
    assert(std::get<Lips>(Lips::create(lips.y(), lips.size(), lips.lipsType(), lips.lipsColor())) ==
            lips);
    assert(!(lips != lips));

    const Glasses glasses{mii.glasses()};
    assert(std::get<Glasses>(Glasses::fromBytes(glasses.toBytes())) == glasses);
    assert(std::get<Glasses>(Glasses::create(glasses.y(), glasses.size(), glasses.glassesType(),
                   glasses.glassesColor())) == glasses);
    assert(!(glasses != glasses));

    const FacialHair facialHair{mii.facialHair()};
    assert(std::get<FacialHair>(FacialHair::fromBytes(facialHair.toBytes())) == facialHair);
    assert(std::get<FacialHair>(FacialHair::create(facialHair.beardType(),
                   facialHair.mustacheType(), facialHair.color(), facialHair.mustacheSize(),
                   facialHair.mustacheY())) == facialHair);
    assert(!(facialHair != facialHair));

    const Mole mole{mii.mole()};
    assert(std::get<Mole>(Mole::fromBytes(mole.toBytes())) == mole);
    assert(std::get<Mole>(Mole::create(mole.hasMole(), mole.x(), mole.y(), mole.size())) == mole);
    assert(!(mole != mole));
}

static void exerciseMii(const Mii &mii, const TempFiles &scratch, Sink &out) {
    out << mii.name() << mii.creatorName() << mii.miiId() << mii.systemId();
    exerciseMiiParts(mii);
    exerciseDateTime(mii.creationDate(), out);

    assert(std::get<Mii>(Mii::createFromBytes(mii.rawData())) == mii);
    const Mii rebuilt{mii.isGirl(), mii.birthday(), mii.favoriteColor(), mii.isFavorite(),
            mii.name(), mii.build(), mii.miiType(), mii.creationDate(), mii.systemId(), mii.head(),
            mii.isMingleEnabled(), mii.downloaded(), mii.hair(), mii.eyebrows(), mii.eyes(),
            mii.nose(), mii.lips(), mii.glasses(), mii.facialHair(), mii.mole(), mii.creatorName()};
    // The Mii type is read from the top 3 bits of the Mii ID, several values of which map to the
    // same type, so the rebuilt ID only matches when those bits are the type's original value
    assert((rebuilt.miiId() & 0x1FFFFFFF) == (mii.miiId() & 0x1FFFFFFF));
    if (mii.miiId() >> 29 == toByte(mii.miiType())) {
        assert(rebuilt == mii && !(rebuilt != mii));
    }

    assert(std::holds_alternative<std::monostate>(mii.saveToFile(scratch.mii)));
    assert(std::get<Mii>(Mii::createFromFile(scratch.mii)) == mii);

    // Setting every field to its own value leaves the Mii unchanged
    Mii copy{mii};
    copy.setIsGirl(mii.isGirl());
    copy.setBirthday(mii.birthday());
    copy.setFavoriteColor(mii.favoriteColor());
    copy.setIsFavorite(mii.isFavorite());
    copy.setName(mii.name());
    copy.setBuild(mii.build());
    copy.setMiiType(mii.miiType());
    copy.setCreationDate(mii.creationDate());
    copy.setSystemId(mii.systemId());
    copy.setHead(mii.head());
    copy.setMingleEnabled(mii.isMingleEnabled());
    copy.setDownloaded(mii.downloaded());
    copy.setHair(mii.hair());
    copy.setEyebrows(mii.eyebrows());
    copy.setEyes(mii.eyes());
    copy.setNose(mii.nose());
    copy.setLips(mii.lips());
    copy.setGlasses(mii.glasses());
    copy.setFacialHair(mii.facialHair());
    copy.setMole(mii.mole());
    copy.setCreatorName(mii.creatorName());
    assert(copy == mii);
}

static void exerciseHeader(const Header &header, const std::filesystem::path &path,
        const TempFiles &scratch, Sink &out) {
    const auto raw{header.rawData()};
    out << header.slotId() << header.controller() << header.ghostType() << header.driftType()
        << header.decompressedInputDataLength() << header.isCompressed();
    assert(header.isAutomaticDrift() == (header.driftType() == DriftType::Automatic));
    assert(header.rawData(header.isCompressed(), header.decompressedInputDataLength()) == raw);
    assert(header.miiCrc16() == crc16(header.mii().rawData()));
    assert(detail::readBigEndian<std::uint16_t>(raw.data() + 0x86) == header.miiCrc16());

    exerciseInGameTime(header.finishTime(), out);
    exerciseDate(header.dateSet(), out);
    exerciseCombo(header.combo(), out);
    exerciseLocation(header.location(), out);
    exerciseMii(header.mii(), scratch, out);

    assert(header.lapCount() <= Header::kMaxLapCount);
    const auto lapSplitTimes{header.lapSplitTimes()};
    assert(lapSplitTimes.size() == header.lapCount());
    std::array<InGameTime, Header::kMaxLapCount> allLapSplitTimes{};
    for (std::size_t lap{}; lap < lapSplitTimes.size(); ++lap) {
        assert(std::get<InGameTime>(header.lapSplitTime(lap)) == lapSplitTimes[lap]);
        allLapSplitTimes[lap] = lapSplitTimes[lap];
        exerciseInGameTime(lapSplitTimes[lap], out);
    }
    assert(std::holds_alternative<Header::Error>(header.lapSplitTime(header.lapCount())));

    assert(std::get<Header>(Header::createFromBytes(raw)).rawData() == raw);
    assert(std::get<Header>(Header::createFromFile(path)).rawData() == raw);
    assert(std::get<Mii>(Mii::createFromFile(path)) == header.mii());

    const Header rebuilt{header.finishTime(), header.slotId(), header.combo(), header.dateSet(),
            header.controller(), header.ghostType(), header.driftType(), header.lapCount(),
            allLapSplitTimes, header.location(), header.mii()};
    assert(rebuilt.rawData(header.isCompressed(), header.decompressedInputDataLength()) == raw);

    // Setting every field to its own value leaves the header unchanged
    Header copy{header};
    copy.setFinishTime(header.finishTime());
    copy.setSlotId(header.slotId());
    copy.setCombo(header.combo());
    copy.setDateSet(header.dateSet());
    copy.setController(header.controller());
    copy.setCompressed(header.isCompressed());
    copy.setGhostType(header.ghostType());
    copy.setDriftType(header.driftType());
    copy.setAutomaticDrift(header.isAutomaticDrift());
    copy.setDecompressedInputDataLength(header.decompressedInputDataLength());
    for (std::size_t lap{}; lap < lapSplitTimes.size(); ++lap) {
        copy.setLapSplitTime(lap, lapSplitTimes[lap]);
    }
    // Out of range, so this does nothing
    copy.setLapSplitTime(header.lapCount(), InGameTime{});
    copy.setLocation(header.location());
    copy.setMii(header.mii());
    copy.mii().setIsFavorite(header.mii().isFavorite());
    assert(copy.rawData() == raw);
}

static void exerciseControllerInput(const ControllerInput &input, const Controller controller,
        Sink &out) {
    out << input << input.dpad() << input.driftFlag();

    const StickInput stick{input.stick()};
    out << stick.isImpossible(controller);
    assert(std::get<StickInput>(StickInput::fromByte(stick.toByte())) == stick);
    assert(std::get<StickInput>(StickInput::create(stick.x(), stick.y())) == stick);
    assert(!(stick != stick));

    const ControllerInput rebuilt{input.accelerator(), input.brake(), input.brakeDrift(),
            input.driftFlag(), input.item(), input.pause(), input.unknownFaceButton(), input.dpad(),
            input.stick(), input.frameDuration()};
    assert(rebuilt == input && !(rebuilt != input) && rebuilt.faceButtonsEqualTo(input));
}

static void exerciseInputData(const InputData &inputData, const Header &header, Sink &out) {
    const auto &inputs{inputData.controllerInputs()};
    const auto ranges{inputData.frameRanges()};
    assert(!inputs.empty());
    assert(ranges.size() == inputs.size());
    for (const ControllerInput &input : inputs) {
        exerciseControllerInput(input, header.controller(), out);
    }

    const std::uint32_t totalFrames{inputData.totalFrameDuration()};
    assert(ranges.back().end == totalFrames + 1);
    assert(ranges.front().contains(1));
    assert(inputData.inputIndexAtFrame(1) == std::size_t{0});
    assert(inputData.inputIndexAtFrame(totalFrames) == inputs.size() - 1);
    assert(!inputData.inputIndexAtFrame(0) && !inputData.inputIndexAtFrame(totalFrames + 1));
    assert(inputData.inputAtFrame(1) == inputs.front());
    assert(inputData.inputAtFrame(totalFrames) == inputs.back());
    assert(!inputData.inputAtFrame(0) && !inputData.inputAtFrame(totalFrames + 1));
    assert(inputData.frameRangeAtIndex(0) == ranges.front());
    assert(inputData.frameRangeAtIndex(inputs.size() - 1) == ranges.back());
    assert(!inputData.frameRangeAtIndex(inputs.size()));

    assert(inputData.containsIllegalBrakeOrDriftInputs() ==
            !inputData.illegalInputFrames().empty());
    assert(inputData.totalHoldDuration(&ControllerInput::accelerator) <= totalFrames);
    assert(inputData.totalHoldDuration(&ControllerInput::brake) <= totalFrames);
    assert(inputData.totalDriftDuration() <= totalFrames);
    assert(inputData.pressCount(&ControllerInput::item) <= inputs.size());
    out << inputData.pressCount(&ControllerInput::item);

    assert(inputData.decompressedLength() ==
            8 +
                    2 *
                            (inputData.faceButtonInputCount() + inputData.stickInputCount() +
                                    inputData.dpadButtonInputCount()));

    // Both serializations decode back to the same inputs
    for (const auto &raw : {std::get<std::vector<std::uint8_t>>(inputData.rawData()),
                 std::get<std::vector<std::uint8_t>>(
                         inputData.rawData(CompressionMethod::Vanilla))}) {
        const auto reparsed{std::get<InputData>(InputData::createFromBytes(raw))};
        assert(reparsed.controllerInputs() == inputs);
        assert(reparsed.compressed() == inputData.compressed());
    }

    InputData copy{inputData};
    copy.setCompressed(!inputData.compressed());
    assert(copy != inputData);
    copy.setCompressed(inputData.compressed());
    copy.setCompressionMethod(inputData.compressionMethod());
    assert(copy == inputData);
}

static void exerciseShroomstrat(const Shroomstrat &shroomstrat, Sink &out) {
    out << shroomstrat << shroomstrat.toString();
    const auto raw{shroomstrat.toRawBytes()};
    assert(raw[0] == shroomstrat.shroom1Usage().value_or(0));
    assert(raw[1] == shroomstrat.shroom2Usage().value_or(0));
    assert(raw[2] == shroomstrat.shroom3Usage().value_or(0));
    assert(std::get<Shroomstrat>(Shroomstrat::create(raw[0], raw[1], raw[2],
                   shroomstrat.lapCount())) == shroomstrat);
    assert(!(shroomstrat != shroomstrat));

    const auto counts{shroomstrat.toVector()};
    assert(counts.size() == shroomstrat.lapCount());
    std::uint32_t used{};
    for (const std::uint16_t count : counts) {
        used += count;
    }
    assert(used <= 3);

    const auto unusedCounts{Shroomstrat::unused(shroomstrat.lapCount()).toVector()};
    assert(std::all_of(unusedCounts.begin(), unusedCounts.end(),
            [](const std::uint16_t count) { return count == 0; }));
}

static void exerciseExactInGameTime(const ExactInGameTime &time, Sink &out) {
    out << time;
    const ExactInGameTime rebuilt{time.minutes(), time.seconds(), time.picoseconds()};
    assert(rebuilt.totalPicoseconds() == time.totalPicoseconds());
    assert(ExactInGameTime::fromPicoseconds(static_cast<std::int64_t>(time.totalPicoseconds()))
                    .totalPicoseconds() == time.totalPicoseconds());

    ExactInGameTime sum{time};
    sum += ExactInGameTime{};
    assert((sum + ExactInGameTime{}).totalPicoseconds() == time.totalPicoseconds());
}

static void exerciseExactLapTimes(const std::vector<ExactInGameTime> &lapTimes,
        const std::size_t lapCount, Sink &out) {
    assert(lapTimes.size() == lapCount);
    for (const ExactInGameTime &lapTime : lapTimes) {
        exerciseExactInGameTime(lapTime, out);
    }
}

static void exerciseCtgpVersion(const CTGPVersion &version, Sink &out) {
    out << version << footer::ctgp::toString(version) << version.majorVersion()
        << version.minorVersion() << version.revision() << version.subrevision().value_or(0);
    assert(!(version != version));
}

static void exerciseCtgpFooter(const CTGPFooter &footer, const Header &header,
        const std::vector<std::uint8_t> &fileBytes, Sink &out) {
    const auto raw{footer.rawData()};
    assert(std::get<CTGPFooter>(CTGPFooter::createFromBytes(fileBytes)).rawData() == raw);
    assert(raw.size() == footer.length() && !footer.empty());
    assert(footer.length() == (footer.footerVersion() >= 7 ? 0xE0U : 0xD0U));
    out << +footer.footerVersion() << footer.category() << +footer.categoryByte()
        << +footer.shortcutByte() << footer.playerId();

    out << footer.securityData().size() << footer.trackSha1().size()
        << footer.finishTrueTimeDifferenceData().size();
    out << footer.securityDataV3().has_value() << footer.securityDataV5().has_value()
        << footer.antiTasSecurityData().has_value();

    const CTGPVersion coreVersion{footer.coreVersion()};
    exerciseCtgpVersion(coreVersion, out);
    assert(std::get<CTGPVersion>(CTGPVersion::coreFromBytes(coreVersion.toCoreBytes())) ==
            coreVersion);
    // Footer version 1 has no CORE version, so its release versions are inferred instead
    if (footer.footerVersion() >= 2) {
        assert(CTGPVersion::releaseVersionsFromBytes(coreVersion.toCoreBytes()) ==
                footer.possibleReleaseVersions());
    }
    if (const auto &releases{footer.possibleReleaseVersions()}) {
        for (const CTGPVersion &release : *releases) {
            exerciseCtgpVersion(release, out);
        }
    }

    exerciseExactInGameTime(footer.exactFinishTime(), out);
    out << footer.exactFinishTimeUnreliable() << footer.exactLapTimesUnreliable();
    const auto exactLapTimes{footer.exactLapTimes()};
    exerciseExactLapTimes(exactLapTimes, header.lapCount(), out);
    for (std::size_t lap{}; lap < exactLapTimes.size(); ++lap) {
        assert(std::get<ExactInGameTime>(footer.exactLapTime(lap)).totalPicoseconds() ==
                exactLapTimes[lap].totalPicoseconds());
    }
    assert(std::holds_alternative<CTGPFooter::Error>(footer.exactLapTime(exactLapTimes.size())));
    assert(footer.lapTrueTimeDifferenceData().size() == header.lapCount());
    if (const auto intersections{footer.lapSplitDubiousIntersections()}) {
        assert(intersections->size() == header.lapCount());
    }
    if (const auto region{footer.discRegion()}) {
        out << *region;
    }

    exerciseDateTime(footer.rtcRaceBegins(), out);
    exerciseDateTime(footer.rtcRaceEnd(), out);
    out << footer.rtcTimePaused().count() << footer.rtcTimePausedTicks()
        << footer.rtcRaceStartTicks() << footer.rtcRaceEndTicks();
    for (const InGameTime pauseTime : footer.pauseTimes()) {
        exerciseInGameTime(pauseTime, out);
    }

    out << footer.antiTasDeliberatelyDisabled().value_or(false)
        << footer.myStuffEnabled().value_or(false) << footer.myStuffUsed().value_or(false)
        << footer.usbGameCubeEnabled().value_or(false)
        << footer.finalLapDubiousIntersection().value_or(false);
    out << footer.cannoned() << footer.wentOob() << footer.potentialSlowdown()
        << footer.potentialRapidfire() << footer.potentiallyCheatedGhost()
        << footer.hasMiiDataReplaced() << footer.hasNameReplaced() << footer.respawns();
    exerciseShroomstrat(footer.shroomstrat(), out);

    CTGPFooter copy{footer};
    copy.setGhostSha1(footer.ghostSha1());
    assert(copy.rawData() == raw);
}

static void exerciseSpFooter(const SPFooter &footer, const Header &header,
        const std::vector<std::uint8_t> &fileBytes, Sink &out) {
    const auto raw{footer.rawData()};
    assert(std::get<SPFooter>(SPFooter::createFromBytes(fileBytes)).rawData() == raw);
    assert(raw.size() == footer.length() && !footer.empty());
    out << footer.footerVersion() << footer.trackSha1().size();

    assert(footer.possibleSpVersions() == SPVersion::fromFooterVersion(footer.footerVersion()));
    if (const auto &versions{footer.possibleSpVersions()}) {
        for (const SPVersion &version : *versions) {
            out << version << version.majorVersion() << version.minorVersion()
                << version.revision();
            assert(version.toFooterVersion() == footer.footerVersion());
            assert(!(version != version));
        }
    }

    exerciseExactInGameTime(footer.exactFinishTime(), out);
    out << footer.exactFinishTimeUnreliable() << footer.exactLapTimesUnreliable();
    const auto exactLapTimes{footer.exactLapTimes()};
    exerciseExactLapTimes(exactLapTimes, header.lapCount(), out);
    ExactInGameTime lapTotal{};
    for (std::size_t lap{}; lap < exactLapTimes.size(); ++lap) {
        assert(std::get<ExactInGameTime>(footer.exactLapTime(lap)).totalPicoseconds() ==
                exactLapTimes[lap].totalPicoseconds());
        lapTotal += exactLapTimes[lap];
    }
    assert(lapTotal.totalPicoseconds() == footer.exactFinishTime().totalPicoseconds());
    assert(std::holds_alternative<SPFooter::Error>(footer.exactLapTime(exactLapTimes.size())));
    assert(footer.lapTrueTimeDifferenceData().size() == header.lapCount());

    out << footer.is200cc() << footer.hasUltraShortcut() << footer.hasHorizontalWallGlitch()
        << footer.hasWallride() << footer.isVanillaModeEnabled().value_or(false)
        << footer.hasSimplifiedControls().value_or(false) << footer.setInMirror().value_or(false);
    if (const auto shroomstrat{footer.shroomstrat()}) {
        exerciseShroomstrat(*shroomstrat, out);
    }
}

static void exerciseFooter(const FooterType &footer, const Header &header,
        const std::vector<std::uint8_t> &fileBytes, Sink &out) {
    assert(footer.isCtgp() + footer.isSp() + footer.isUnknown() == 1);
    assert((footer.ctgpFooter() != nullptr) == footer.isCtgp());
    assert((footer.spFooter() != nullptr) == footer.isSp());
    assert((footer.unknownFooter() != nullptr) == footer.isUnknown());
    assert(footer.variant().index() == (footer.isCtgp() ? 0U : footer.isSp() ? 1U : 2U));

    // The footer sits between the base CRC-32 and the file's trailing CRC-32
    const auto raw{footer.rawData()};
    assert(raw.size() + 4 <= fileBytes.size());
    assert(std::equal(raw.begin(), raw.end(),
            fileBytes.end() - 4 - static_cast<std::ptrdiff_t>(raw.size())));

    if (const auto *ctgpFooter{footer.ctgpFooter()}) {
        exerciseCtgpFooter(*ctgpFooter, header, fileBytes, out);
    } else if (const auto *spFooter{footer.spFooter()}) {
        exerciseSpFooter(*spFooter, header, fileBytes, out);
    }
}

struct CollectionStats {
    std::size_t ghosts{};
    std::size_t ctgpFooters{};
    std::size_t spFooters{};
    std::size_t unknownFooters{};
    std::size_t noFooters{};
    std::size_t sinkBytes{};
};

static void exerciseGhost(const std::filesystem::path &path, const TempFiles &scratch,
        CollectionStats &stats) {
    Sink out{};
    const auto fileBytes{readBytes(path)};
    auto ghost{std::get<Ghost>(Ghost::createFromFile(path))};
    const auto fromBytes{std::get<Ghost>(Ghost::createFromBytes(fileBytes))};
    assert(fromBytes.header().rawData() == ghost.header().rawData());
    assert(fromBytes.inputData() == ghost.inputData());

    const Ghost &constGhost{ghost};
    const Header &header{constGhost.header()};
    exerciseHeader(header, path, scratch, out);
    exerciseInputData(constGhost.inputData(), header, out);
    exerciseShroomstrat(constGhost.shroomstrat(), out);

    std::size_t footerSize{};
    // Parsed ghosts preserve their footer, if they have one
    assert(constGhost.shouldPreserveExternalFooter());
    if (const auto &footer{constGhost.footer()}) {
        footerSize = footer->rawData().size();
        exerciseFooter(*footer, header, fileBytes, out);
        if (const auto *ctgpFooter{footer->ctgpFooter()}) {
            assert(constGhost.shroomstrat() == ctgpFooter->shroomstrat());
            ++stats.ctgpFooters;
        } else if (const auto *spFooter{footer->spFooter()}) {
            if (spFooter->shroomstrat()) {
                assert(constGhost.shroomstrat() == *spFooter->shroomstrat());
            }
            ++stats.spFooters;
        } else {
            ++stats.unknownFooters;
        }
    } else {
        ++stats.noFooters;
    }

    const auto raw{std::get<std::vector<std::uint8_t>>(ghost.rawData())};
    if (constGhost.footer()) {
        assert(raw == fileBytes);
    }
    assert(header.isCompressed() == constGhost.inputData().compressed());
    assert(header.decompressedInputDataLength() == constGhost.inputData().decompressedLength());
    const auto reparsed{std::get<Ghost>(Ghost::createFromBytes(raw))};
    assert(reparsed.header().rawData() == header.rawData());
    assert(reparsed.inputData().controllerInputs() == constGhost.inputData().controllerInputs());
    assert(std::get<std::uint32_t>(ghost.fileCrc32()) ==
            detail::readBigEndian<std::uint32_t>(raw.data() + raw.size() - 4));
    assert(std::get<std::uint32_t>(ghost.fileCrc32()) ==
            crc32(ByteSpan{raw}.first(raw.size() - 4)));
    // A footer follows the base CRC-32 of the header and input data
    const std::size_t baseSize{raw.size() - 4 - (constGhost.footer() ? footerSize + 4 : 0)};
    assert(std::get<std::uint32_t>(constGhost.baseCrc32()) == crc32(ByteSpan{raw}.first(baseSize)));
    assert(std::get<std::uint32_t>(constGhost.baseCrc32()) ==
            detail::readBigEndian<std::uint32_t>(raw.data() + baseSize));

    // The stored ghost SHA-1 is already correct, so updating it changes nothing
    assert(std::holds_alternative<std::monostate>(ghost.updateGhostSha1()));
    assert(std::get<std::vector<std::uint8_t>>(ghost.rawData()) == raw);
    assert(std::holds_alternative<std::monostate>(ghost.saveToFile(scratch.ghost)));
    assert(readBytes(scratch.ghost) == raw);

    // Without the footer, the shroomstrat is estimated and the footer is not written
    ghost.setShouldPreserveExternalFooter(false);
    exerciseShroomstrat(ghost.shroomstrat(), out);
    const auto withoutFooter{std::get<std::vector<std::uint8_t>>(ghost.rawData())};
    const auto reparsedWithoutFooter{std::get<Ghost>(Ghost::createFromBytes(withoutFooter))};
    assert(!reparsedWithoutFooter.footer());
    assert(reparsedWithoutFooter.inputData().controllerInputs() ==
            ghost.inputData().controllerInputs());
    ghost.setShouldPreserveExternalFooter(true);

    // Toggling compression round-trips the inputs, and toggling back restores the serialization
    const bool compressed{ghost.header().isCompressed()};
    ghost.setInputDataCompressed(!compressed);
    assert(ghost.header().isCompressed() != compressed &&
            ghost.inputData().compressed() != compressed);
    const auto toggled{std::get<Ghost>(
            Ghost::createFromBytes(std::get<std::vector<std::uint8_t>>(ghost.rawData())))};
    assert(toggled.inputData().controllerInputs() == ghost.inputData().controllerInputs());
    ghost.setInputDataCompressed(compressed);
    assert(std::get<std::vector<std::uint8_t>>(ghost.rawData()) == raw);

    // The mutable accessors reach the same objects as the const ones
    ghost.header().setGhostType(header.ghostType());
    assert(&ghost.inputData().controllerInputs() == &constGhost.inputData().controllerInputs());
    if (auto &footer{ghost.footer()}) {
        assert(&footer->variant() == &constGhost.footer()->variant());
        if (auto *ctgpFooter{footer->ctgpFooter()}) {
            ctgpFooter->setGhostSha1(ctgpFooter->ghostSha1());
        }
        out << (footer->spFooter() != nullptr);
    }

    // A new ghost from the same header and inputs has no footer and synced header fields
    const Ghost rebuilt{header, constGhost.inputData()};
    assert(!rebuilt.footer() && !rebuilt.shouldPreserveExternalFooter());
    assert(rebuilt.header().isCompressed() == header.isCompressed());
    assert(rebuilt.header().decompressedInputDataLength() == header.decompressedInputDataLength());
    assert(rebuilt.inputData() == constGhost.inputData());

    ++stats.ghosts;
    stats.sinkBytes += out.str().size();
}

void testGhostCollection() {
    const auto directory{ghostPath("ctgp_ghost_collection")};
    if (!std::filesystem::is_directory(directory)) {
        std::cout << "Skipping ghost collection test: " << directory.string() << " not found.\n";
        return;
    }

    const auto start{std::chrono::steady_clock::now()};

    const auto temporaryDirectory{std::filesystem::temp_directory_path()};
    const TempFiles scratch{temporaryDirectory / "librkg_collection_ghost.rkg",
            temporaryDirectory / "librkg_collection_mii.miigx"};
    CollectionStats stats{};
    for (const auto &entry : std::filesystem::directory_iterator{directory}) {
        if (entry.is_regular_file()) {
            exerciseGhost(entry.path(), scratch, stats);
        }
    }
    std::filesystem::remove(scratch.ghost);
    std::filesystem::remove(scratch.mii);

    const std::chrono::duration<double> elapsed{std::chrono::steady_clock::now() - start};

    assert(stats.ghosts > 0);
    std::cout << "Ghost collection: " << stats.ghosts << " ghosts (" << stats.ctgpFooters
              << " CTGP, " << stats.spFooters << " SP, " << stats.unknownFooters
              << " unknown footer, " << stats.noFooters << " no footer), " << stats.sinkBytes
              << " bytes formatted.\n";
    std::cout << "Ghost collection total time: " << elapsed.count() << " s\n";
}
