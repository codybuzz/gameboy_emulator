
#include "cpu.h"
#include "cpu_opcodes.h"
#include <cstdint>

uint16_t Cpu::_add(uint16_t dst, uint16_t src) {
    auto res = static_cast<uint16_t>(dst + src);

    set_flag_n(false);
    set_flag_h((res & 0x0FFF) < (src & 0x0FFF));
    set_flag_c(res < src);

    return res;
}

uint16_t Cpu::_add(uint16_t dst, int8_t src) {
    auto res = static_cast<uint16_t>(dst + src);

    set_flag_z(false);
    set_flag_n(false);
    set_flag_h((res & 0x0F) < (src & 0x0F));
    set_flag_c((res & 0xFF) < (src & 0xFF));

    return res;
}

uint8_t Cpu::_add(uint8_t dst, uint8_t src, bool with_carry) {
    auto carry = static_cast<uint8_t>(with_carry ? get_flag_c() : 0);
    auto res = static_cast<uint8_t>(dst + src + carry);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h((src ^ dst ^ res) & 0x10);
    set_flag_c(res < (src + carry));

    return res;
}

uint8_t Cpu::_and(uint8_t dst, uint8_t src) {
    auto res = static_cast<uint8_t>(dst & src);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(true);
    set_flag_c(false);

    return res;
}

void Cpu::_bit(uint8_t val, int bit) {
    set_flag_z(!(val & (1U << bit)));
    set_flag_n(false);
    set_flag_h(true);
}

void Cpu::_cmp (uint8_t dst, uint8_t src) {
    _sub(dst, src, false); // same flags, just throw away the result
}

uint8_t Cpu::_cpl(uint8_t val) {
    set_flag_n(true);
    set_flag_h(true);
    return static_cast<uint8_t>(~val);
}

uint8_t Cpu::_da(uint8_t val) {
    auto res = val;
    if (get_flag_n()) {
        int adj = 0;
        if (get_flag_h())
            adj += 0x06;
        if (get_flag_c())
            adj += 0x60;
        res = static_cast<uint8_t>(val - adj);
    } else {
        if (get_flag_c() || val > 0x99) {
            res += 0x60;
            set_flag_c(true);
        }
        if (get_flag_h() || (val & 0x0F) >  0x09)
            res += 0x06;
    }

    set_flag_z(res == 0);
    set_flag_h(false);

    return res;
}

uint8_t Cpu::_dec(uint8_t val) {
    auto res = static_cast<uint8_t>(--val);

    set_flag_z(res == 0);
    set_flag_n(true);
    set_flag_h((res & 0x0F) == 0x0F);

    return res;
}

uint16_t Cpu::_dec(uint16_t val) {
    return static_cast<uint16_t>(--val);
}

uint8_t Cpu::_inc(uint8_t val) {
    auto res = static_cast<uint8_t>(++val);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(!(res & 0x0F));

    return res;
}

uint16_t Cpu::_inc(uint16_t val) {
    return static_cast<uint16_t>(++val);
}

uint8_t Cpu::_or (uint8_t dst, uint8_t src) {
    auto res = static_cast<uint8_t>(dst | src);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(false);

    return res;
}

uint8_t Cpu::_res(uint8_t val, uint8_t bit) {
    return static_cast<uint8_t>(val & ~(1U << bit));
}

uint8_t Cpu::_rl(uint8_t val) {
    auto msb = (val & (1U << 7));
    auto carry = static_cast<uint8_t>(get_flag_c());
    auto res = static_cast<uint8_t>((val << 1) | carry);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(static_cast<bool>(msb));

    return res;
}

uint8_t Cpu::_rlc(uint8_t val) {
    auto msb = (val & (1U << 7)) ? 1U : 0U;
    auto res = static_cast<uint8_t>((val << 1) | msb);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(static_cast<bool>(msb));

    return res;
}

uint8_t Cpu::_rr(uint8_t val) {
    auto lsb = (val & 1U);
    auto carry = static_cast<uint8_t>(get_flag_c());
    auto res = static_cast<uint8_t>((val >> 1) | (carry << 7));

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(static_cast<bool>(lsb));

    return res;
}

uint8_t Cpu::_rrc(uint8_t val) {
    auto lsb = (val & 1U);
    auto res = static_cast<uint8_t>((val >> 1) | (lsb << 7));

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(static_cast<bool>(lsb));

    return res;
}

uint8_t Cpu::_set(uint8_t val, uint8_t bit) {
    return static_cast<uint8_t>(val | (1U << bit));
}

uint8_t Cpu::_sla(uint8_t val) {
    auto msb = (val & (1U << 7));
    auto res = static_cast<uint8_t>(val << 1);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(static_cast<bool>(msb));

    return res;
}

uint8_t Cpu::_sra(uint8_t val) {
    auto lsb = (val & 1U);
    auto msb = (val & (1U << 7));
    auto res = static_cast<uint8_t>((val >> 1) | msb);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(static_cast<bool>(lsb));

    return res;
}

uint8_t Cpu::_srl(uint8_t val) {
    auto lsb = (val & 1U);
    auto res = static_cast<uint8_t>(val >> 1);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(static_cast<bool>(lsb));

    return res;
}

uint8_t Cpu::_sub(uint8_t dst, uint8_t src, bool with_carry) {
    auto carry = static_cast<uint8_t>(with_carry ? get_flag_c() : 0);
    auto res = static_cast<uint8_t>(dst - src - carry);

    set_flag_z(res == 0);
    set_flag_n(true);
    set_flag_h((src ^ dst ^ res) & 0x10);
    set_flag_c(dst < (src + carry));

    return res;
}

uint8_t Cpu::_swap(uint8_t val) {
    uint8_t high = (val & 0x0F);
    uint8_t low = ((val & 0xF0) >> 4);
    auto res = static_cast<uint8_t>(((high << 4) | low));

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(false);

    return res;
}

uint8_t Cpu::_xor(uint8_t dst, uint8_t src) {
    auto res = static_cast<uint8_t>(dst ^ src);

    set_flag_z(res == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(false);

    return res;
}

// flag operations
void Cpu::instr_ccf() {
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(!get_flag_c());
}

void Cpu::instr_scf() {
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(true);
}

// 16-bit operations
void Cpu::instr_add(Reg16& dst, Reg16& src) {
    dst = _add(dst, src);
}

void Cpu::instr_add(Reg16& dst, int8_t src) {
    dst = _add(dst, src);
}

void Cpu::instr_dec(Reg16& reg) {
    reg = _dec(static_cast<uint16_t>(reg));
}

void Cpu::instr_inc(Reg16& reg) {
    reg = _inc(static_cast<uint16_t>(reg));
}

void Cpu::instr_ld(Reg16& dst, Reg16& src) {
    dst = src;
}

void Cpu::instr_ld_word(Addr addr, Reg16& reg) {
    instr_ld(mem(addr), reg & 0xFF);
    instr_ld(mem(addr + 1), reg >> 8);
}

void Cpu::instr_pop(Reg16& reg) {
    uint8_t byte_low = _memory.read_byte(regs.SP++);
    uint8_t byte_high = _memory.read_byte(regs.SP++);
    reg = (byte_high << 8) | byte_low;
}

void Cpu::instr_push(Reg16& reg) {
    _memory.write_byte(--regs.SP, reg >> 8);
    _memory.write_byte(--regs.SP, reg & 0xFF);
}

// program flow operations
void Cpu::instr_call(Addr addr) {
    instr_push(regs.PC);
    regs.PC = addr;
}

void Cpu::instr_call_cond(Addr addr, bool condition) {
    if (condition) {
        increment_cycle(3);
        instr_call(addr);
    }
}

void Cpu::instr_jmp(Addr addr) {
    regs.PC = addr;
}

void Cpu::instr_jmp_cond(Addr addr, bool condition) {
    if (condition) {
        increment_cycle();
        instr_jmp(addr);
    }
}

void Cpu::instr_jmp_rel(uint8_t offset) {
    regs.PC += static_cast<int8_t>(offset);
}

void Cpu::instr_jmp_rel_cond(uint8_t offset, bool condition) {
    if (condition) {
        increment_cycle();
        instr_jmp_rel(offset);
    }
}

void Cpu::instr_ret() {
    instr_pop(regs.PC);
}

void Cpu::instr_ret_cond(bool condition) {
    if (condition) {
        increment_cycle(3);
        instr_ret();
    }
}

void Cpu::instr_rst(Addr addr) {
    instr_push(regs.PC);
    instr_jmp(addr);
}
