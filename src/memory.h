#ifndef _MEMORY_H
#define _MEMORY_H

#include <cstdint>
#include <vector>

class Memory {
public:
    Memory() : _memory(1 << 16, 0) {}
    bool operator==(const Memory& other) const = default;

    uint8_t read_byte(uint16_t addr);
    void write_byte(uint16_t addr, uint8_t data);
    void reset();

private:
    std::vector<uint8_t> _memory;
};

#endif // _MEMORY_H
