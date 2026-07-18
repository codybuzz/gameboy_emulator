
#include "memory.h"

uint8_t Memory::read_byte(uint16_t addr) {
    return _memory[addr];
}

void Memory::write_byte(uint16_t addr, uint8_t data) {
    _memory[addr] = data;
}

void Memory::reset() {
    std::fill(_memory.begin(), _memory.end(), 0);
}
