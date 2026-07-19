#ifndef _CPU_H
#define _CPU_H

#include "memory.h"
#include <cstdint>
#include <iostream>

class Registers {
public:
    // byte aliases
    uint8_t& A = _data[1];
    uint8_t& F = _data[0];
    uint8_t& B = _data[3];
    uint8_t& C = _data[2];
    uint8_t& D = _data[5];
    uint8_t& E = _data[4];
    uint8_t& H = _data[7];
    uint8_t& L = _data[6];

    // word aliases
    uint16_t& AF = reinterpret_cast<uint16_t&>(_data[0]);
    uint16_t& BC = reinterpret_cast<uint16_t&>(_data[2]);
    uint16_t& DE = reinterpret_cast<uint16_t&>(_data[4]);
    uint16_t& HL = reinterpret_cast<uint16_t&>(_data[6]);
    uint16_t& SP = reinterpret_cast<uint16_t&>(_data[8]);
    uint16_t& PC = reinterpret_cast<uint16_t&>(_data[10]);

    Registers() = default;
    friend std::ostream& operator<<(std::ostream& os, const Registers& regs);

private:
    uint8_t _data[12]{};
};

class Cpu {
public:
    Registers regs;

    Cpu(Memory& memory);
    void tick();
    friend std::ostream& operator<<(std::ostream& os, const Cpu& cpu);

private:
    Memory _memory;
    uint64_t _cycle; // m-cycles

    void decode_and_execute(uint8_t instruction);
    uint8_t fetch_instruction_byte();
};

#endif // _CPU_H
