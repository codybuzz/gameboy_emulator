#include "memory.h"
#include <catch2/catch_test_macros.hpp>
#include <unordered_map>

namespace {

constexpr std::size_t expected_memory_size = (1 << 16);

// Generic Memory Tests

TEST_CASE("Initialises to zero", "[generic_memory]") {
    GenericMemory memory{};
    for (auto idx = 0uz; idx < memory.size(); ++idx) {
        REQUIRE(memory.read_byte(static_cast<Addr>(idx)) == 0x00);
    }
}

TEST_CASE("Resets", "[generic_memory]") {
    GenericMemory memory{};
    for (auto idx = 0uz; idx < memory.size(); ++idx) {
        memory.write_byte(static_cast<Addr>(idx), 0xFF);
        REQUIRE(memory.read_byte(static_cast<Addr>(idx)) == 0xFF);
    }
    memory.reset();
    for (auto idx = 0uz; idx < memory.size(); ++idx) {
        REQUIRE(memory.read_byte(static_cast<Addr>(idx)) == 0x00);
    }
}

TEST_CASE("Random reads and writes", "[generic_memory]") {
    GenericMemory memory{};
    std::unordered_map<Addr, Byte> memory_map = {
        {0x0000, 0x38},
        {0x1234, 0x82},
        {0xA63F, 0x11},
        {0xFFFF, 0xAA},
    };
    for (const auto& [addr, byte] : memory_map) {
        REQUIRE(memory.read_byte(addr) == 0x00);
        memory.write_byte(addr, byte);
        REQUIRE(memory.read_byte(addr) == byte);
    }
}

TEST_CASE("Check size", "[generic_memory]") {
    GenericMemory memory{};
    REQUIRE(memory.size() == expected_memory_size);
}

TEST_CASE("Equality works", "[generic_memory]") {
    GenericMemory memory{};
    GenericMemory other;
    REQUIRE(memory == other);
    other.write_byte(0x0000, 0xFF);
    REQUIRE_FALSE(memory == other);
    memory.write_byte(0x0000, 0xFF);
    REQUIRE(memory == other);
    other.reset();
    REQUIRE_FALSE(memory == other);
    memory.reset();
    REQUIRE(memory == other);
}

TEST_CASE("Out of bounds read", "[generic_memory]") {
    GenericMemory memory{};
    // should overflow
    std::size_t out_of_bounds_addr = memory.size() + 1;
    memory.write_byte(0x0001, 0xFF);
    REQUIRE(memory.read_byte(out_of_bounds_addr) == 0xFF);
}

TEST_CASE("Out of bounds write", "[generic_memory]") {
    GenericMemory memory{};
    // should overflow
    std::size_t out_of_bounds_addr = memory.size() + 1;
    memory.write_byte(out_of_bounds_addr, 0xFF);
    REQUIRE(memory.read_byte(0x0001) == 0xFF);
}

// Gameboy Memory Tests
// TODO

}; // namespace
