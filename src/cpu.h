#ifndef _CPU_H
#define _CPU_H

#include "memory.h"
#include "registers.hpp"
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
    bool operator==(const Cpu& other) const;

private:
    Memory& _memory;
    uint64_t _cycle = 0; // m-cycles
    bool interupts_enabled = false;

    Word fetch_instruction_word();
    Byte fetch_instruction_byte();
    bool get_flag_c();
    bool get_flag_h();
    bool get_flag_n();
    bool get_flag_z();
    void increment_cycle(uint64_t n_cycles = 1);
    void set_bit(Reg8& reg, uint8_t idx, bool value);
    void set_flag_c(bool value);
    void set_flag_h(bool value);
    void set_flag_n(bool value);
    void set_flag_z(bool value);

    // at the end for readability
    void execute_instruction(uint8_t instruction);
    void execute_cb_instruction(uint8_t instruction);

    // instructions
    void instr_add(Reg16& dst, Reg16& src);
    void instr_add(Reg8& dst, Reg8& src, bool with_carry = false);
    void instr_add(Reg8& reg, Addr addr, bool with_carry = false);
    void instr_add(Reg8& reg, bool with_carry = false);
    void instr_and(Reg8& dst, Reg8& src);
    void instr_and(Reg8& reg);
    void instr_and(Reg8& reg, Addr addr);
    void instr_bit(Addr addr, uint8_t bit);
    void instr_bit(Reg8& reg, uint8_t bit);
    void instr_call();
    void instr_call_cond(bool condition);
    void instr_cmp(Reg8& dst, Reg8& src);
    void instr_cmp(Reg8& reg);
    void instr_cmp(Reg8& reg, Addr addr);
    void instr_dec(Reg16& reg);
    void instr_dec(Reg8& reg);
    void instr_inc(Reg16& reg);
    void instr_inc(Reg8& reg);
    void instr_jmp();
    void instr_jmp_cond(bool condition);
    void instr_jmp_rel();
    void instr_jmp_rel_cond(bool condition);
    void instr_ld(Addr addr, Reg8& reg);
    void instr_ld(Reg16& reg);
    void instr_ld(Reg8& dst, Reg8& src);
    void instr_ld(Reg8& reg);
    void instr_ld(Reg8& reg, Addr addr);
    void instr_or(Reg8& dst, Reg8& src);
    void instr_or(Reg8& reg);
    void instr_or(Reg8& reg, Addr addr);
    void instr_pop(Reg16& reg);
    void instr_push(Reg16& reg);
    void instr_res(Addr addr, uint8_t bit);
    void instr_res(Reg8& reg, uint8_t bit);
    void instr_ret();
    void instr_ret_cond(bool condition);
    void instr_rl(Addr addr);
    void instr_rl(Reg8& reg);
    void instr_rlc(Addr addr);
    void instr_rlc(Reg8& reg);
    void instr_rr(Addr addr);
    void instr_rr(Reg8& reg);
    void instr_rrc(Addr addr);
    void instr_rrc(Reg8& reg);
    void instr_set(Addr addr, uint8_t bit);
    void instr_set(Reg8& reg, uint8_t bit);
    void instr_sla(Addr addr);
    void instr_sla(Reg8& reg);
    void instr_sra(Addr addr);
    void instr_sra(Reg8& reg);
    void instr_srl(Addr addr);
    void instr_srl(Reg8& reg);
    void instr_sub(Reg8& dst, Reg8& src, bool with_carry = false);
    void instr_sub(Reg8& reg, Addr addr, bool with_carry = false);
    void instr_sub(Reg8& reg, bool with_carry = false);
    void instr_swap(Addr addr);
    void instr_swap(Reg8& reg);
    void instr_xor(Reg8& dst, Reg8& src);
    void instr_xor(Reg8& reg);
    void instr_xor(Reg8& reg, Addr addr);
};

#endif // _CPU_H
