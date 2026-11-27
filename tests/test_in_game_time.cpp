#include "test_in_game_time.hpp"
#include <cassert>
#include <sstream>
#include <rkg/header/InGameTime.hpp>
#include <variant>

using namespace rkg::header;

static void testInvalidMinutesCreate() {
    constexpr auto time{InGameTime::create(103, 0, 0)};
    assert(std::holds_alternative<InGameTime::Error>(time));
}

static void testInvalidSecondsCreate() {
    constexpr auto time{InGameTime::create(0, 75, 0)};
    assert(std::holds_alternative<InGameTime::Error>(time));
}

static void testInvalidMillisecondsCreate() {
    constexpr auto time{InGameTime::create(0, 0, 1564)};
    assert(std::holds_alternative<InGameTime::Error>(time));
}

static void testInvalidMinutesSet() {
    auto time{std::get<InGameTime>(InGameTime::create(0, 0, 0))};
    assert(std::holds_alternative<InGameTime::Error>(time.setMinutes(102)));
}

static void testInvalidSecondsSet() {
    auto time{std::get<InGameTime>(InGameTime::create(0, 0, 0))};
    assert(std::holds_alternative<InGameTime::Error>(time.setSeconds(75)));
}

static void testInvalidMillisecondsSet() {
    auto time{std::get<InGameTime>(InGameTime::create(0, 0, 0))};
    assert(std::holds_alternative<InGameTime::Error>(time.setMilliseconds(1564)));
}

static void testValidInGameTimes() {
    auto time1{std::get<InGameTime>(InGameTime::create(0, 0, 0))};
    auto time2{std::get<InGameTime>(InGameTime::create(1, 3, 904))};
    auto time3{std::get<InGameTime>(InGameTime::create(5, 59, 999))};
    auto time4{std::get<InGameTime>(InGameTime::create(99, 59, 999))};
    auto time5{std::get<InGameTime>(InGameTime::create(1, 44, 497))};

    time1.setMinutes(10);
    time1.setSeconds(1);
    time1.setMilliseconds(432);

    time2.setMinutes(4);
    time2.setSeconds(25);
    time2.setMilliseconds(290);

    time3.setMinutes(2);
    time3.setSeconds(16);
    time3.setMilliseconds(577);

    time4.setMinutes(3);
    time4.setSeconds(2);
    time4.setMilliseconds(1);

    time5.setMinutes(67);
    time5.setSeconds(41);
    time5.setMilliseconds(420);
}

static void testAddition() {
    constexpr InGameTime time1{
            std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(59'796))};
    constexpr InGameTime time2{
            std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(58'000))};

    assert((time1 + time2).totalMilliseconds() ==
            time1.totalMilliseconds() + time2.totalMilliseconds());
}

static void testSubtraction() {
    constexpr InGameTime time1{
            std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(59'796))};
    constexpr InGameTime time2{
            std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(58'000))};

    assert((time1 - time2).totalMilliseconds() ==
            time1.totalMilliseconds() - time2.totalMilliseconds());
}

static void testMaxAddition() {
    constexpr InGameTime time1{
            std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(5'999'998))};
    constexpr InGameTime time2{std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(10))};

    assert((time1 + time2).totalMilliseconds() == InGameTime::kMaxTotalMilliseconds);
}

static void testMinSubtraction() {
    constexpr InGameTime time1{
            std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(5'999'998))};
    constexpr InGameTime time2{std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(10))};

    assert((time2 - time1).totalMilliseconds() == 0);
}

static void testCreateFromTotalMilliseconds() {
    constexpr InGameTime time1{
            std::get<InGameTime>(InGameTime::createFromTotalMilliseconds(999'999))};
    assert(time1.totalMilliseconds() == 999'999);
}

static void testInvalidCreateFromTotalMilliseconds() {
    constexpr auto time1{InGameTime::createFromTotalMilliseconds(9'999'999)};
    assert(std::holds_alternative<InGameTime::Error>(time1));
}

static void testPrintInGameTime() {
    constexpr InGameTime time1{std::get<InGameTime>(InGameTime::create(1, 44, 497))};
    std::ostringstream sstream{};
    sstream << time1;
    assert(sstream.str() == "01:44.497");
}

static void testComparingInGameTime() {
    constexpr InGameTime time1{std::get<InGameTime>(InGameTime::create(0, 5, 399))};
    constexpr InGameTime time2{std::get<InGameTime>(InGameTime::create(1, 3, 904))};
    constexpr InGameTime time3{std::get<InGameTime>(InGameTime::create(1, 44, 497))};
    constexpr InGameTime time4{std::get<InGameTime>(InGameTime::create(1, 3, 904))};

    assert(time1 < time2);
    assert(time3 > time2);
    assert(time2 == time4);
    assert(time4 >= time2);
    assert(time2 <= time4);
    assert(time1 != time4);
    assert(time4 <= time2);
    assert(time2 >= time4);
}

static void testStorableBounds() {
    assert(std::holds_alternative<InGameTime>(InGameTime::create(99, 59, 999)));
    assert(std::get<InGameTime::Error>(InGameTime::create(102, 0, 0)) ==
            InGameTime::Error::MinutesInvalid);
    assert(std::get<InGameTime::Error>(InGameTime::create(0, 63, 0)) ==
            InGameTime::Error::SecondsInvalid);
    assert(std::get<InGameTime::Error>(InGameTime::create(0, 0, 1011)) ==
            InGameTime::Error::MillisecondsInvalid);
}

static void testAdditionCarry() {
    const auto noCarry{std::get<InGameTime>(InGameTime::create(0, 25, 540)) +
            std::get<InGameTime>(InGameTime::create(0, 19, 127))};
    assert(noCarry.minutes() == 0);
    assert(noCarry.seconds() == 44);
    assert(noCarry.milliseconds() == 667);

    const auto carry{std::get<InGameTime>(InGameTime::create(0, 59, 600)) +
            std::get<InGameTime>(InGameTime::create(0, 0, 500))};
    assert(carry.minutes() == 1);
    assert(carry.seconds() == 0);
    assert(carry.milliseconds() == 100);

    // 25540 + 19127 + 19237 = 63904 ms = 1:03.904
    InGameTime total{};
    for (const InGameTime &lap : {std::get<InGameTime>(InGameTime::create(0, 25, 540)),
                 std::get<InGameTime>(InGameTime::create(0, 19, 127)),
                 std::get<InGameTime>(InGameTime::create(0, 19, 237))}) {
        total += lap;
    }
    assert(total.totalMilliseconds() == 63904);
}

static void testMilliseconds() {
    assert(std::get<InGameTime>(InGameTime::create(1, 3, 904)).totalMilliseconds() == 63904);
    assert(std::get<InGameTime>(InGameTime::create(0, 0, 0)).totalMilliseconds() == 0);

    const auto original{std::get<InGameTime>(InGameTime::create(1, 23, 456))};
    const auto reconstructed{std::get<InGameTime>(
            InGameTime::createFromTotalMilliseconds(original.totalMilliseconds()))};
    assert(reconstructed.minutes() == 1);
    assert(reconstructed.seconds() == 23);
    assert(reconstructed.milliseconds() == 456);
}

static void testRawBytes() {
    const auto original{std::get<InGameTime>(InGameTime::create(1, 23, 456))};
    const auto bytes{original.toBytes()};
    // minutes(7) + seconds(7) + ms(10) = 24 bits = 3 bytes
    const auto minutes{bytes[0] >> 1};
    const auto seconds{((bytes[0] & 0x01) << 6) | (bytes[1] >> 2)};
    const auto milliseconds{((bytes[1] & 0x03) << 8) | bytes[2]};
    assert(minutes == 1);
    assert(seconds == 23);
    assert(milliseconds == 456);
    assert(InGameTime::fromBytes(bytes) == original);
}

void testInGameTime() {
    testInvalidMinutesCreate();
    testInvalidSecondsCreate();
    testInvalidMillisecondsCreate();
    testInvalidMinutesSet();
    testInvalidSecondsSet();
    testInvalidMillisecondsSet();
    testValidInGameTimes();
    testAddition();
    testSubtraction();
    testMaxAddition();
    testMinSubtraction();
    testCreateFromTotalMilliseconds();
    testInvalidCreateFromTotalMilliseconds();
    testPrintInGameTime();
    testComparingInGameTime();
    testStorableBounds();
    testAdditionCarry();
    testMilliseconds();
    testRawBytes();
}
