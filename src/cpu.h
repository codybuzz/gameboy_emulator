#ifndef _CPU_H
#define _CPU_H

#include "memory.h"
#include "registers.hpp"
#include <cstdint>
#include <concepts>
#include <type_traits>
#include <iostream>

#define IDX_C_FLAG 4
#define IDX_H_FLAG 5
#define IDX_N_FLAG 6
#define IDX_Z_FLAG 7

namespace {

template <class T>
concept ByteLoc = std::same_as<std::remove_cvref_t<T>, Reg8> || std::same_as<std::remove_cvref_t<T>, Mem8>;

template <class T>
concept ByteSrc = ByteLoc<T> || std::same_as<std::remove_cvref_t<T>, uint8_t>;

}; // namespace

class Cpu {
public:
    Cpu(Memory& memory) : _memory(memory) {}

    Registers regs;
    void tick();
    bool is_halted() const { return halted || stopped; }
    friend std::ostream& operator<<(std::ostream& os, const Cpu& cpu);
    bool operator==(const Cpu& other) const;

private:
    Memory& _memory;
    uint64_t _cycle = 0; // m-cycles
    uint64_t _wait_cycles = 0; // m-cycles
    // state flags
    bool halted = false;
    bool stopped = false;
    bool interupts_enabled = false;
    bool execute_cb = false;

    Mem8 mem(Addr addr) { return Mem8(_memory, addr); }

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
    uint8_t _add(uint8_t dst, uint8_t src, bool with_carry);
    uint16_t _add(uint16_t dst, int8_t val);
    uint16_t _add(uint16_t dst, uint16_t src);
    uint8_t _and(uint8_t dst, uint8_t src);
    void _bit(uint8_t val, int bit);
    void _cmp (uint8_t dst, uint8_t src);
    uint8_t _cpl(uint8_t val);
    uint8_t _da(uint8_t val);
    uint8_t _dec(uint8_t val);
    uint16_t _dec(uint16_t val);
    uint8_t _inc(uint8_t val);
    uint16_t _inc(uint16_t val);
    uint8_t _or (uint8_t dst, uint8_t src);
    uint8_t _res(uint8_t val, uint8_t bit);
    uint8_t _rl(uint8_t val);
    uint8_t _rlc(uint8_t val);
    uint8_t _rr(uint8_t val);
    uint8_t _rrc(uint8_t val);
    uint8_t _set(uint8_t val, uint8_t bit);
    uint8_t _sla(uint8_t val);
    uint8_t _sra(uint8_t val);
    uint8_t _srl(uint8_t val);
    uint8_t _sub(uint8_t dst, uint8_t src, bool with_carry);
    uint8_t _swap(uint8_t val);
    uint8_t _xor(uint8_t dst, uint8_t src);

    template <class ByteLoc, class ByteSrc>
    void instr_add(ByteLoc&& dst, ByteSrc&& src, bool with_carry = false) { dst = _add(dst, src, with_carry); }

    template <class ByteLoc, class ByteSrc>
    void instr_and(ByteLoc&& dst, ByteSrc&& src) { dst = _and(dst, src); }

    template <class ByteLoc>
    void instr_bit(ByteLoc&& val, uint8_t bit) { _bit(val, bit); }

    template <class ByteLoc, class ByteSrc>
    void instr_cmp (ByteLoc&& dst, ByteSrc&& src) { _cmp(dst, src); }

    template <class ByteLoc>
    void instr_cpl(ByteLoc&& val) { val = _cpl(val); }

    template <class ByteLoc>
    void instr_da(ByteLoc&& val) { val = _da(val); }

    template <class ByteLoc>
    void instr_dec(ByteLoc&& val) { val = _dec(val); }

    template <class ByteLoc>
    void instr_inc(ByteLoc&& val) { val = _inc(val); }

    template <class ByteLoc, class ByteSrc>
    void instr_ld(ByteLoc&& dst, ByteSrc&& src) { dst = src; }

    template <class ByteLoc, class ByteSrc>
    void instr_or(ByteLoc&& dst, ByteSrc&& src) { dst = _or(dst, src); }

    template <class ByteLoc>
    void instr_res(ByteLoc&& val, uint8_t bit) { val = _res(val, bit); }

    template <class ByteLoc>
    void instr_rl(ByteLoc&& val) { val = _rl(val); }

    template <class ByteLoc>
    void instr_rlc(ByteLoc&& val) { val = _rlc(val); }

    template <class ByteLoc>
    void instr_rr(ByteLoc&& val) { val = _rr(val); }

    template <class ByteLoc>
    void instr_rrc(ByteLoc&& val) { val = _rrc(val); }

    template <class ByteLoc>
    void instr_set(ByteLoc&& val, uint8_t bit) { val = _set(val, bit); }

    template <class ByteLoc>
    void instr_sla(ByteLoc&& val) { val = _sla(val); }

    template <class ByteLoc>
    void instr_sra(ByteLoc&& val) { val = _sra(val); }

    template <class ByteLoc>
    void instr_srl(ByteLoc&& val) { val = _srl(val); }

    template <class ByteLoc, class ByteSrc>
    void instr_sub(ByteLoc&& dst, ByteSrc&& src, bool with_carry = false) { dst = _sub(dst, src, with_carry); }

    template <class ByteLoc>
    void instr_swap(ByteLoc&& val) { val = _swap(val); }

    template <class ByteLoc, class ByteSrc>
    void instr_xor(ByteLoc&& dst, ByteSrc&& src) { dst = _xor(dst, src); }

    // flag operations
    void instr_ccf();
    void instr_scf();

    // 16-bit operations
    void instr_add(Reg16& dst, Reg16& src);
    void instr_add(Reg16& reg, int8_t val);
    void instr_dec(Reg16& reg);
    void instr_inc(Reg16& reg);
    void instr_ld(Reg16& dst, Reg16& src);
    void instr_ld_word(Addr addr, Reg16& reg);
    void instr_pop(Reg16& reg);
    void instr_push(Reg16& reg);

    // program flow operations
    void instr_call(Addr addr);
    void instr_call_cond(Addr addr, bool condition);
    void instr_jmp(Addr addr);
    void instr_jmp_cond(Addr addr, bool condition);
    void instr_jmp_rel(uint8_t offset);
    void instr_jmp_rel_cond(uint8_t offset, bool condition);
    void instr_ret();
    void instr_ret_cond(bool condition);
    void instr_rst(Addr addr);
};

#endif // _CPU_H
