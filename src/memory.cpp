#include "memory.h"

bool GenericMemory::operator==(const GenericMemory& other) const {
    return (_memory == other._memory);
}

Byte GenericMemory::read_byte(Addr addr) {
    return _memory[addr];
}

void GenericMemory::write_byte(Addr addr, Byte data) {
    _memory[addr] = data;
}

void GenericMemory::reset() {
    std::fill(_memory.begin(), _memory.end(), 0);
}

std::size_t GenericMemory::size() {
    return _memory.size();
}

bool GameboyMemory::operator==(const GameboyMemory& other) const {
    return (_memory == other._memory);
}

Byte GameboyMemory::read_byte(Addr addr) {
    return _memory[addr];
}

void GameboyMemory::write_byte(Addr addr, Byte data) {
    _memory[addr] = data;
}

void GameboyMemory::reset() {
    std::fill(_memory.begin(), _memory.end(), 0);
}

std::size_t GameboyMemory::size() {
    return _memory.size();
}
