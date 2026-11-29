#ifndef _MEMORY_H
#define _MEMORY_H

#include <array>
#include <cstdint>

constexpr std::size_t gameboy_memory_size_bytes = (1 << 16);

using Addr = uint16_t;
using Byte = uint8_t;
using Word = uint16_t;

// TODO: switch this to a template
// concept Memory = requires(T t, Addr addr, Byte data) {
//     { t.read_byte(addr) } -> std::same_as<Byte>;
//     { t.write_byte(addr, data) } -> std::same_as<void>;
//     { t.reset() } -> std::same_as<void>;
//     { t.size() } -> std::same_as<std::size_t>;
// };
class Memory {
public:
    virtual ~Memory() = default;
    virtual Byte read_byte(Addr addr) = 0;
    virtual void write_byte(Addr addr, Byte data) = 0;
    virtual void reset() = 0;
    virtual std::size_t size() = 0;
};

// TODO make this arbitrarily sized
class GenericMemory : public Memory {
public:
    GenericMemory() = default;
    bool operator==(const GenericMemory& other) const;

    Byte read_byte(Addr addr);
    void write_byte(Addr addr, Byte data);
    void reset();
    std::size_t size();

private:
    std::array<Byte, gameboy_memory_size_bytes> _memory{};
};

class GameboyMemory : public Memory {
public:
    GameboyMemory() = default;
    bool operator==(const GameboyMemory& other) const;

    Byte read_byte(Addr addr);
    void write_byte(Addr addr, Byte data);
    void reset();
    std::size_t size();

private:
    std::array<Byte, gameboy_memory_size_bytes> _memory{};
};

// handle to a byte in memory
class Mem8 {
public:
    Mem8(Memory& mem, Addr addr) : _mem(mem), _addr(addr) {}

    operator uint8_t() const { return _mem.read_byte(_addr); }

    Mem8& operator=(uint8_t v)         { _mem.write_byte(_addr, v); return *this; }
    Mem8& operator=(const Mem8& other) { return *this = static_cast<uint8_t>(other); }

    Addr addr() const { return _addr; }

private:
    Memory& _mem;
    Addr _addr;
};

#endif // _MEMORY_H
