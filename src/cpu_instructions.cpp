
#include "cpu.h"
#include "cpu_opcodes.h"

void Cpu::instr_add(Reg16& dst, Reg16& src) {
    dst += src;

    set_flag_n(false);
    set_flag_h((dst & 0x0FFF) < (src & 0x0FFF));
    set_flag_c(dst < src);
}

void Cpu::instr_add(Reg8& dst, Reg8& src, bool with_carry) {
    dst += src + (with_carry ? static_cast<uint8_t>(get_flag_c()) : 0);

    set_flag_z(dst == 0);
    set_flag_n(false);
    set_flag_h((dst & 0x0F) < (src & 0x0F));
    set_flag_c(dst < src);
}

void Cpu::instr_add(Reg8& reg, Addr addr, bool with_carry) {
    auto byte = _memory.read_byte(addr);
    reg += byte + (with_carry ? static_cast<uint8_t>(get_flag_c()) : 0);

    set_flag_z(reg == 0);
    set_flag_n(false);
    set_flag_h((reg & 0x0F) < (byte & 0x0F));
    set_flag_c(reg < byte);
}

void Cpu::instr_add(Reg8& reg, bool with_carry) {
    // TODO
    (void)reg;
    (void)with_carry;
}

void Cpu::instr_and(Reg8& dst, Reg8& src) {
    dst &= src;

    set_flag_z(dst == 0);
    set_flag_n(false);
    set_flag_h(true);
    set_flag_c(false);
}

void Cpu::instr_and(Reg8& reg, Addr addr) {
    reg &= _memory.read_byte(addr);

    set_flag_z(reg == 0);
    set_flag_n(false);
    set_flag_h(true);
    set_flag_c(false);
}

void Cpu::instr_and(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_bit(Addr addr, uint8_t bit) {
    // TODO
    (void)addr;
    (void)bit;
}

void Cpu::instr_bit(Reg8& reg, uint8_t bit) {
    // TODO
    (void)reg;
    (void)bit;
}

void Cpu::instr_call() {
    instr_push(regs.PC);
    regs.PC = fetch_instruction_word();
}

void Cpu::instr_call_cond(bool condition) {
    if (condition) {
        increment_cycle(3);
        instr_call();
    }
}

void Cpu::instr_cmp(Reg8& dst, Reg8& src) {
    auto tmp = dst - src;

    set_flag_z(tmp == 0);
    set_flag_n(true);
    set_flag_h((tmp & 0x0F) > (src & 0x0F));
    set_flag_c(tmp > src);
}

void Cpu::instr_cmp(Reg8& reg, Addr addr) {
    auto byte = _memory.read_byte(addr);
    auto tmp = reg - byte;

    set_flag_z(tmp == 0);
    set_flag_n(true);
    set_flag_h((tmp & 0x0F) > (byte & 0x0F));
    set_flag_c(tmp > byte);
}

void Cpu::instr_cmp(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_dec(Reg16& reg) {
    reg--;
}

void Cpu::instr_dec(Reg8& reg) {
    reg--;

    set_flag_z(reg == 0);
    set_flag_n(true);
    set_flag_h((reg & 0x0F) == 0x0F);
}

void Cpu::instr_inc(Reg16& reg) {
    reg++;
}

void Cpu::instr_inc(Reg8& reg) {
    reg++;

    set_flag_z(reg == 0);
    set_flag_n(false);
    set_flag_h(!(reg & 0x0F));
}

void Cpu::instr_jmp() {
    // TODO
}

void Cpu::instr_jmp_cond(bool condition) {
    if (condition) {
        increment_cycle();
        instr_jmp();
    }
}

void Cpu::instr_jmp_rel() {
    // TODO
}

void Cpu::instr_jmp_rel_cond(bool condition) {
    // TODO
    (void)condition;
}

void Cpu::instr_ld(Addr addr, Reg8& reg) {
    _memory.write_byte(addr, reg);
}

void Cpu::instr_ld(Reg16& reg) {
    reg = fetch_instruction_word();
}

void Cpu::instr_ld(Reg8& dst, Reg8& src) {
    dst = src;
}

void Cpu::instr_ld(Reg8& reg) {
    reg = fetch_instruction_byte();
}

void Cpu::instr_ld(Reg8& reg, Addr addr) {
    reg = _memory.read_byte(addr);
}

void Cpu::instr_or(Reg8& dst, Reg8& src) {
    dst |= src;

    set_flag_z(dst == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(false);
}

void Cpu::instr_or(Reg8& reg, Addr addr) {
    reg |= _memory.read_byte(addr);

    set_flag_z(reg == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(false);
}

void Cpu::instr_or(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_pop(Reg16& reg) {
    uint8_t byte_low = _memory.read_byte(regs.SP++);
    uint8_t byte_high = _memory.read_byte(regs.SP++);
    reg = (byte_high << 8) | byte_low;
}

void Cpu::instr_push(Reg16& reg) {
    _memory.write_byte(regs.SP--, reg >> 8);
    _memory.write_byte(regs.SP--, reg & 0xFF);
}

void Cpu::instr_res(Addr addr, uint8_t bit) {
    // TODO
    (void)addr;
    (void)bit;
}

void Cpu::instr_res(Reg8& reg, uint8_t bit) {
    // TODO
    (void)reg;
    (void)bit;
}

void Cpu::instr_ret() {
    // TODO
}

void Cpu::instr_ret_cond(bool condition) {
    if (condition) {
        increment_cycle(3);
        instr_ret();
    }
}

void Cpu::instr_rl(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_rl(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_rlc(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_rlc(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_rr(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_rr(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_rrc(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_rrc(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_set(Addr addr, uint8_t bit) {
    // TODO
    (void)addr;
    (void)bit;
}

void Cpu::instr_set(Reg8& reg, uint8_t bit) {
    // TODO
    (void)reg;
    (void)bit;
}

void Cpu::instr_sla(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_sla(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_sra(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_sra(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_srl(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_srl(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_sub(Reg8& dst, Reg8& src, bool with_carry) {
    dst -= src + (with_carry ? static_cast<uint8_t>(get_flag_c()) : 0);

    set_flag_z(dst == 0);
    set_flag_n(true);
    set_flag_h((dst & 0x0F) > (src & 0x0F));
    set_flag_c(dst > src);
}

void Cpu::instr_sub(Reg8& reg, Addr addr, bool with_carry) {
    auto byte = _memory.read_byte(addr);
    reg -= byte + (with_carry ? static_cast<uint8_t>(get_flag_c()) : 0);

    set_flag_z(reg == 0);
    set_flag_n(true);
    set_flag_h((reg & 0x0F) > (byte & 0x0F));
    set_flag_c(reg > byte);
}

void Cpu::instr_sub(Reg8& reg, bool with_carry) {
    // TODO
    (void)reg;
    (void)with_carry;
}

void Cpu::instr_swap(Addr addr) {
    // TODO
    (void)addr;
}

void Cpu::instr_swap(Reg8& reg) {
    // TODO
    (void)reg;
}

void Cpu::instr_xor(Reg8& dst, Reg8& src) {
    dst ^= src;

    set_flag_z(dst == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(false);
}

void Cpu::instr_xor(Reg8& reg, Addr addr) {
    reg ^= _memory.read_byte(addr);

    set_flag_z(reg == 0);
    set_flag_n(false);
    set_flag_h(false);
    set_flag_c(false);
}

void Cpu::instr_xor(Reg8& reg) {
    // TODO
    (void)reg;
}
