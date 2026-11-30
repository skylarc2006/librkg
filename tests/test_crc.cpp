#include "test_crc.hpp"
#include <array>
#include <cassert>
#include <rkg/ByteSpan.hpp>
#include <rkg/Crc.hpp>
#include <rkg/detail/Bits.hpp>
#include <string_view>

using namespace rkg;

static ByteSpan text(const std::string_view string) {
    return ByteSpan{reinterpret_cast<const std::uint8_t *>(string.data()), string.size()};
}

static void testCrc16() {
    // CRC-16 CCITT XModem: "123456789" = 0x31C3
    assert(crc16(text("123456789")) == 0x31C3);
    assert(crc16(text("")) == 0x0000);

    // deterministic, same input should always be same output
    assert(crc16(text("A")) == crc16(text("A")));
    assert(crc16(text("A")) != crc16(text("B")));
}

static void testCrc32() {
    // Standard CRC-32: "123456789" = 0xCBF43926
    assert(crc32(text("123456789")) == 0xCBF43926);
    assert(crc32(text("")) == 0x00000000);
    assert(crc32(text("MarioKartWii")) == crc32(text("MarioKartWii")));
    assert(crc32(text("MarioKartWii")) != crc32(text("MarioKartWi")));
}

static void testWriteBits() {
    std::array<std::uint8_t, 1> buffer{};
    detail::writeBits(buffer.data(), 0, 0, 8, 0xAB);
    assert(buffer[0] == 0xAB);

    // bit offset 0, width 4 writes into the upper nibble
    buffer = {};
    detail::writeBits(buffer.data(), 0, 0, 4, 0xF);
    assert(buffer[0] == 0xF0);

    // bit offset 4, width 4 writes into the lower nibble
    buffer = {};
    detail::writeBits(buffer.data(), 0, 4, 4, 0xF);
    assert(buffer[0] == 0x0F);

    // 8 bits starting at bit 4 of byte 0 spans into byte 1
    std::array<std::uint8_t, 2> wideBuffer{};
    detail::writeBits(wideBuffer.data(), 0, 4, 8, 0xAB);
    assert(wideBuffer[0] == 0x0A);
    assert(wideBuffer[1] == 0xB0);

    // the upper nibble is not disturbed when writing to the lower nibble
    buffer = {0xF0};
    detail::writeBits(buffer.data(), 0, 4, 4, 0x0);
    assert(buffer[0] == 0xF0);

    // the upper nibble is cleared and the lower nibble preserved
    buffer = {0xFF};
    detail::writeBits(buffer.data(), 0, 0, 4, 0x0);
    assert(buffer[0] == 0x0F);
}

void testCrc() {
    testCrc16();
    testCrc32();
    testWriteBits();
}
