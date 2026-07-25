#ifndef _CPU_H
#define _CPU_H

#include "memory.h"
#include "registers.h"
#include <cstdint>
#include <iostream>

#define IDX_C_FLAG 4
#define IDX_H_FLAG 5
#define IDX_N_FLAG 6
#define IDX_Z_FLAG 7

class Cpu {
public:
    Registers regs;

    Cpu(Memory& memory);
    void tick();
    friend std::ostream& operator<<(std::ostream& os, const Cpu& cpu);

private:
    Memory _memory;
    uint64_t _cycle; // m-cycles

    void add_reg_pairs(uint16_t& dst, uint16_t& src);
    void dec_reg(uint8_t& reg);
    void dec_reg_pair(uint16_t& reg_pair);
    uint16_t fetch_instruction_word();
    uint8_t fetch_instruction_byte();
    bool get_flag_c();
    bool get_flag_h();
    bool get_flag_n();
    bool get_flag_z();
    void inc_reg(uint8_t& reg);
    void inc_reg_pair(uint16_t& reg_pair);
    void increment_cycle(uint64_t n_cycles = 1);
    void load_addr_to_reg(uint8_t& reg, uint16_t& addr);
    void load_byte_to_reg(uint8_t& reg);
    void load_reg_to_addr(uint16_t& addr, uint8_t& reg);
    void load_reg_to_reg(uint8_t& dst, uint8_t& src);
    void load_word_to_reg_pair(uint16_t& reg_pair);
    void set_bit(uint8_t& reg, uint8_t idx, bool value);
    void set_flag_c(bool value);
    void set_flag_h(bool value);
    void set_flag_n(bool value);
    void set_flag_z(bool value);

    // at the end for readability
    void execute_instruction(uint8_t instruction);
    void execute_special_instruction(uint8_t instruction);
};

#endif // _CPU_H
