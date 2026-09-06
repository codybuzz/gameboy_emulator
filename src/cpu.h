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
    Cpu(Memory& memory) : _memory(memory) {}

    Registers regs;
    void tick();
    friend std::ostream& operator<<(std::ostream& os, const Cpu& cpu);
    bool operator==(const Cpu& other) const = default;

private:
    Memory _memory;
    uint64_t _cycle; // m-cycles

    void add_addr_to_reg(Reg8& reg, uint16_t addr, bool with_carry = false);
    void add_reg_pairs(Reg16& dst, Reg16& src);
    void add_regs(Reg8& dst, Reg8& src, bool with_carry = false);
    void and_addr_and_reg(Reg8& reg, uint16_t addr);
    void and_regs(Reg8& dst, Reg8& src);
    void compare_addr_and_reg(Reg8& reg, uint16_t addr);
    void compare_regs(Reg8& dst, Reg8& src);
    void dec_reg(Reg8& reg);
    void dec_reg_pair(Reg16& reg_pair);
    uint16_t fetch_instruction_word();
    uint8_t fetch_instruction_byte();
    bool get_flag_c();
    bool get_flag_h();
    bool get_flag_n();
    bool get_flag_z();
    void inc_reg(Reg8& reg);
    void inc_reg_pair(Reg16& reg_pair);
    void increment_cycle(uint64_t n_cycles = 1);
    void load_addr_to_reg(Reg8& reg, uint16_t addr);
    void load_byte_to_reg(Reg8& reg);
    void load_reg_to_addr(uint16_t addr, Reg8& reg);
    void load_reg_to_reg(Reg8& dst, Reg8& src);
    void load_word_to_reg_pair(Reg16& reg_pair);
    void or_addr_and_reg(Reg8& reg, uint16_t addr);
    void or_regs(Reg8& dst, Reg8& src);
    void set_bit(Reg8& reg, uint8_t idx, bool value);
    void set_flag_c(bool value);
    void set_flag_h(bool value);
    void set_flag_n(bool value);
    void set_flag_z(bool value);
    void sub_regs(Reg8& dst, Reg8& src, bool with_carry = false);
    void sub_addr_from_reg(Reg8& reg, uint16_t addr, bool with_carry = false);
    void xor_addr_and_reg(Reg8& reg, uint16_t addr);
    void xor_regs(Reg8& dst, Reg8& src);

    // at the end for readability
    void execute_instruction(uint8_t instruction);
    void execute_special_instruction(uint8_t instruction);
};

#endif // _CPU_H
