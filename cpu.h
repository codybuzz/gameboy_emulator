#ifndef _CPU_H
#define _CPU_H

#include "memory.h"
#include "registers.h"
#include <cstdint>
#include <iostream>

class Cpu {
public:
    Registers regs;

    Cpu(Memory& memory);
    void tick();
    friend std::ostream& operator<<(std::ostream& os, const Cpu& cpu);

private:
    Memory _memory;
    uint64_t _cycle; // m-cycles

    uint16_t fetch_instruction_word();
    uint8_t fetch_instruction_byte();
    void dec_reg(uint8_t& reg);
    void inc_reg(uint8_t& reg);
    void inc_reg_pair(uint16_t& reg_pair);
    void increment_cycle(uint64_t n_cycles = 1);
    void load_byte(uint8_t& reg);
    void load_word(uint16_t& reg_pair);

    // at the end for readability
    void execute_instruction(uint8_t instruction);
    void execute_special_instruction(uint8_t instruction);
};

#endif // _CPU_H
