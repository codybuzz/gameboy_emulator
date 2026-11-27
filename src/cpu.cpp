
#include "cpu.h"
#include "cpu_opcodes.h"
#include "memory.h"
#include "logger.h"
#include <iostream>

void Cpu::tick() {
    // fetch
    uint8_t instruction = fetch_instruction_byte();

    // decode/execute
    execute_instruction(instruction);

}

std::ostream& operator<<(std::ostream& os, const Cpu& cpu) {
    os << cpu.regs;
    return os;
}

bool Cpu::operator==(const Cpu& other) const {
    // FIXME: memory excluded from equality...
    return (regs == other.regs
            && _cycle == other._cycle
            && interupts_enabled == other.interupts_enabled);
}

uint16_t Cpu::fetch_instruction_word() {
    uint8_t byte_low = _memory.read_byte(regs.PC++);
    uint8_t byte_high = _memory.read_byte(regs.PC++);
    return (byte_high << 8) | byte_low;
}

uint8_t Cpu::fetch_instruction_byte() {
    return _memory.read_byte(regs.PC++);
}

bool Cpu::get_flag_c() {
    return static_cast<bool>((1 << IDX_C_FLAG) & regs.F);
}

bool Cpu::get_flag_h() {
    return static_cast<bool>((1 << IDX_H_FLAG) & regs.F);
}

bool Cpu::get_flag_n() {
    return static_cast<bool>((1 << IDX_N_FLAG) & regs.F);
}

bool Cpu::get_flag_z() {
    return static_cast<bool>((1 << IDX_Z_FLAG) & regs.F);
}

void Cpu::increment_cycle(uint64_t n_cycles) {
    _cycle += n_cycles;
}

void Cpu::set_bit(Reg8& reg, uint8_t idx, bool value) {
    if (value) {
        reg |= (1U << idx);
    } else {
        reg &= ~(1U << idx);
    }
}

void Cpu::set_flag_c(bool value) {
    set_bit(regs.F, IDX_C_FLAG, value);
}

void Cpu::set_flag_h(bool value) {
    set_bit(regs.F, IDX_H_FLAG, value);
}

void Cpu::set_flag_n(bool value) {
    set_bit(regs.F, IDX_N_FLAG, value);
}

void Cpu::set_flag_z(bool value) {
    set_bit(regs.F, IDX_Z_FLAG, value);
}

void Cpu::execute_instruction(uint8_t instruction) {
    auto opcode = opcodes[instruction];
    LOG_DEBUG("CPU", "{}", opcode.disassembly);
    increment_cycle(opcode.m_cycles);

    // TODO explicitly cast to Addr for clarity
    switch (instruction) {
        case 0x00: break;
        case 0x01: instr_ld(regs.BC); break;
        case 0x02: instr_ld(static_cast<Addr>(regs.BC), regs.A); break;
        case 0x03: instr_inc(regs.BC); break;
        case 0x04: instr_inc(regs.B); break;
        case 0x05: instr_dec(regs.B); break;
        case 0x06: instr_ld(regs.B); break;
        case 0x07: instr_rlc(regs.A); break;
        case 0x08: break; // TODO
        case 0x09: instr_add(regs.HL, regs.BC); break;
        case 0x0A: instr_ld(regs.A, regs.BC); break;
        case 0x0B: instr_dec(regs.BC); break;
        case 0x0C: instr_inc(regs.C); break;
        case 0x0D: instr_dec(regs.C); break;
        case 0x0E: instr_ld(regs.C); break;
        case 0x0F: instr_rrc(regs.A); break;
        case 0x10: break; // TODO
        case 0x11: instr_ld(regs.DE); break;
        case 0x12: instr_ld(regs.DE, regs.A); break;
        case 0x13: instr_inc(regs.DE); break;
        case 0x14: instr_inc(regs.D); break;
        case 0x15: instr_dec(regs.D); break;
        case 0x16: instr_ld(regs.D); break;
        case 0x17: instr_rl(regs.A); break;
        case 0x18: instr_jmp_rel(); break;
        case 0x19: instr_add(regs.HL, regs.DE); break;
        case 0x1A: instr_ld(regs.A, regs.DE); break;
        case 0x1B: instr_dec(regs.DE); break;
        case 0x1C: instr_inc(regs.E); break;
        case 0x1D: instr_dec(regs.E); break;
        case 0x1E: instr_ld(regs.E); break;
        case 0x1F: instr_rr(regs.A); break;
        case 0x20: instr_jmp_rel_cond(!get_flag_z()); break;
        case 0x21: instr_ld(regs.HL); break;
        case 0x22: instr_ld(regs.HL, regs.A); instr_inc(regs.HL); break;
        case 0x23: instr_inc(regs.HL); break;
        case 0x24: instr_inc(regs.H); break;
        case 0x25: instr_dec(regs.H); break;
        case 0x26: instr_ld(regs.H); break;
        case 0x27: break; // TODO
        case 0x28: instr_jmp_rel_cond(get_flag_z()); break;
        case 0x29: instr_add(regs.HL, regs.HL); break;
        case 0x2A: instr_ld(regs.A, regs.HL); instr_inc(regs.HL); break;
        case 0x2B: instr_dec(regs.HL); break;
        case 0x2C: instr_inc(regs.L); break;
        case 0x2D: instr_dec(regs.L); break;
        case 0x2E: instr_ld(regs.L); break;
        case 0x2F: break; // TODO
        case 0x30: instr_jmp_rel_cond(!get_flag_c()); break;
        case 0x31: instr_ld(regs.DE); break;
        case 0x32: instr_ld(regs.HL, regs.A); instr_dec(regs.HL); break;
        case 0x33: instr_inc(regs.SP); break;
        case 0x34: break; // TODO
        case 0x35: break; // TODO
        case 0x36: break; // TODO
        case 0x37: break; // TODO
        case 0x38: instr_jmp_rel_cond(get_flag_c()); break;
        case 0x39: instr_add(regs.HL, regs.SP); break;
        case 0x3A: instr_ld(regs.A, regs.HL); instr_dec(regs.HL); break;
        case 0x3B: instr_dec(regs.SP); break;
        case 0x3C: instr_inc(regs.A); break;
        case 0x3D: instr_dec(regs.A); break;
        case 0x3E: instr_ld(regs.A); break;
        case 0x3F: break; // TODO
        case 0x40: instr_ld(regs.B, regs.B); break;
        case 0x41: instr_ld(regs.B, regs.C); break;
        case 0x42: instr_ld(regs.B, regs.D); break;
        case 0x43: instr_ld(regs.B, regs.E); break;
        case 0x44: instr_ld(regs.B, regs.H); break;
        case 0x45: instr_ld(regs.B, regs.L); break;
        case 0x46: instr_ld(regs.B, regs.HL); break;
        case 0x47: instr_ld(regs.B, regs.A); break;
        case 0x48: instr_ld(regs.C, regs.B); break;
        case 0x49: instr_ld(regs.C, regs.C); break;
        case 0x4A: instr_ld(regs.C, regs.D); break;
        case 0x4B: instr_ld(regs.C, regs.E); break;
        case 0x4C: instr_ld(regs.C, regs.H); break;
        case 0x4D: instr_ld(regs.C, regs.L); break;
        case 0x4E: instr_ld(regs.C, regs.HL); break;
        case 0x4F: instr_ld(regs.C, regs.A); break;
        case 0x50: instr_ld(regs.D, regs.B); break;
        case 0x51: instr_ld(regs.D, regs.C); break;
        case 0x52: instr_ld(regs.D, regs.D); break;
        case 0x53: instr_ld(regs.D, regs.E); break;
        case 0x54: instr_ld(regs.D, regs.H); break;
        case 0x55: instr_ld(regs.D, regs.L); break;
        case 0x56: instr_ld(regs.D, regs.HL); break;
        case 0x57: instr_ld(regs.D, regs.A); break;
        case 0x58: instr_ld(regs.E, regs.B); break;
        case 0x59: instr_ld(regs.E, regs.C); break;
        case 0x5A: instr_ld(regs.E, regs.D); break;
        case 0x5B: instr_ld(regs.E, regs.E); break;
        case 0x5C: instr_ld(regs.E, regs.H); break;
        case 0x5D: instr_ld(regs.E, regs.L); break;
        case 0x5E: instr_ld(regs.E, regs.HL); break;
        case 0x5F: instr_ld(regs.E, regs.A); break;
        case 0x60: instr_ld(regs.H, regs.B); break;
        case 0x61: instr_ld(regs.H, regs.C); break;
        case 0x62: instr_ld(regs.H, regs.D); break;
        case 0x63: instr_ld(regs.H, regs.E); break;
        case 0x64: instr_ld(regs.H, regs.H); break;
        case 0x65: instr_ld(regs.H, regs.L); break;
        case 0x66: instr_ld(regs.H, regs.HL); break;
        case 0x67: instr_ld(regs.H, regs.A); break;
        case 0x68: instr_ld(regs.L, regs.B); break;
        case 0x69: instr_ld(regs.L, regs.C); break;
        case 0x6A: instr_ld(regs.L, regs.D); break;
        case 0x6B: instr_ld(regs.L, regs.E); break;
        case 0x6C: instr_ld(regs.L, regs.H); break;
        case 0x6D: instr_ld(regs.L, regs.L); break;
        case 0x6E: instr_ld(regs.L, regs.HL); break;
        case 0x6F: instr_ld(regs.L, regs.A); break;
        case 0x70: instr_ld(regs.HL, regs.B); break;
        case 0x71: instr_ld(regs.HL, regs.C); break;
        case 0x72: instr_ld(regs.HL, regs.D); break;
        case 0x73: instr_ld(regs.HL, regs.E); break;
        case 0x74: instr_ld(regs.HL, regs.H); break;
        case 0x75: instr_ld(regs.HL, regs.L); break;
        case 0x76: break; // TODO
        case 0x77: instr_ld(regs.HL, regs.A); break;
        case 0x78: instr_ld(regs.A, regs.B); break;
        case 0x79: instr_ld(regs.A, regs.C); break;
        case 0x7A: instr_ld(regs.A, regs.D); break;
        case 0x7B: instr_ld(regs.A, regs.E); break;
        case 0x7C: instr_ld(regs.A, regs.H); break;
        case 0x7D: instr_ld(regs.A, regs.L); break;
        case 0x7E: instr_ld(regs.A, regs.HL); break;
        case 0x7F: instr_ld(regs.A, regs.A); break;
        case 0x80: instr_add(regs.A, regs.B); break;
        case 0x81: instr_add(regs.A, regs.C); break;
        case 0x82: instr_add(regs.A, regs.D); break;
        case 0x83: instr_add(regs.A, regs.E); break;
        case 0x84: instr_add(regs.A, regs.H); break;
        case 0x85: instr_add(regs.A, regs.L); break;
        case 0x86: instr_add(regs.A, regs.HL); break;
        case 0x87: instr_add(regs.A, regs.A); break;
        case 0x88: instr_add(regs.A, regs.B, true); break;
        case 0x89: instr_add(regs.A, regs.C, true); break;
        case 0x8A: instr_add(regs.A, regs.D, true); break;
        case 0x8B: instr_add(regs.A, regs.E, true); break;
        case 0x8C: instr_add(regs.A, regs.H, true); break;
        case 0x8D: instr_add(regs.A, regs.L, true); break;
        case 0x8E: instr_add(regs.A, regs.HL, true); break;
        case 0x8F: instr_add(regs.A, regs.A, true); break;
        case 0x90: instr_sub(regs.A, regs.B); break;
        case 0x91: instr_sub(regs.A, regs.C); break;
        case 0x92: instr_sub(regs.A, regs.D); break;
        case 0x93: instr_sub(regs.A, regs.E); break;
        case 0x94: instr_sub(regs.A, regs.H); break;
        case 0x95: instr_sub(regs.A, regs.L); break;
        case 0x96: instr_sub(regs.A, regs.HL); break;
        case 0x97: instr_sub(regs.A, regs.A); break;
        case 0x98: instr_sub(regs.A, regs.B, true); break;
        case 0x99: instr_sub(regs.A, regs.C, true); break;
        case 0x9A: instr_sub(regs.A, regs.D, true); break;
        case 0x9B: instr_sub(regs.A, regs.E, true); break;
        case 0x9C: instr_sub(regs.A, regs.H, true); break;
        case 0x9D: instr_sub(regs.A, regs.L, true); break;
        case 0x9E: instr_sub(regs.A, regs.HL, true); break;
        case 0x9F: instr_sub(regs.A, regs.A, true); break;
        case 0xA0: instr_and(regs.A, regs.B); break;
        case 0xA1: instr_and(regs.A, regs.C); break;
        case 0xA2: instr_and(regs.A, regs.D); break;
        case 0xA3: instr_and(regs.A, regs.E); break;
        case 0xA4: instr_and(regs.A, regs.H); break;
        case 0xA5: instr_and(regs.A, regs.L); break;
        case 0xA6: instr_and(regs.A, regs.HL); break;
        case 0xA7: instr_and(regs.A, regs.A); break;
        case 0xA8: instr_xor(regs.A, regs.B); break;
        case 0xA9: instr_xor(regs.A, regs.C); break;
        case 0xAA: instr_xor(regs.A, regs.D); break;
        case 0xAB: instr_xor(regs.A, regs.E); break;
        case 0xAC: instr_xor(regs.A, regs.H); break;
        case 0xAD: instr_xor(regs.A, regs.L); break;
        case 0xAE: instr_xor(regs.A, regs.HL); break;
        case 0xAF: instr_xor(regs.A, regs.A); break;
        case 0xB0: instr_or(regs.A, regs.B); break;
        case 0xB1: instr_or(regs.A, regs.C); break;
        case 0xB2: instr_or(regs.A, regs.D); break;
        case 0xB3: instr_or(regs.A, regs.E); break;
        case 0xB4: instr_or(regs.A, regs.H); break;
        case 0xB5: instr_or(regs.A, regs.L); break;
        case 0xB6: instr_or(regs.A, regs.HL); break;
        case 0xB7: instr_or(regs.A, regs.A); break;
        case 0xB8: instr_cmp(regs.A, regs.B); break;
        case 0xB9: instr_cmp(regs.A, regs.C); break;
        case 0xBA: instr_cmp(regs.A, regs.D); break;
        case 0xBB: instr_cmp(regs.A, regs.E); break;
        case 0xBC: instr_cmp(regs.A, regs.H); break;
        case 0xBD: instr_cmp(regs.A, regs.L); break;
        case 0xBE: instr_cmp(regs.A, regs.HL); break;
        case 0xBF: instr_cmp(regs.A, regs.A); break;

        case 0xC0: instr_ret_cond(!get_flag_z()); break;
        case 0xC1: instr_pop(regs.BC); break;
        case 0xC2: instr_jmp_cond(!get_flag_z()); break;
        case 0xC3: instr_jmp(); break;
        case 0xC4: instr_call_cond(!get_flag_z()); break;
        case 0xC5: instr_push(regs.BC); break;
        case 0xC6: instr_add(regs.A); break;

        case 0xC8: instr_ret_cond(get_flag_z()); break;
        case 0xCA: instr_jmp_cond(get_flag_z()); break;
        case 0xCB: execute_cb_instruction(fetch_instruction_byte()); break;
        case 0xCC: instr_call_cond(get_flag_z()); break;
        case 0xCD: instr_call(); break;
        case 0xCE: instr_add(regs.A, true); break;

        case 0xD0: instr_ret_cond(!get_flag_c()); break;
        case 0xD1: instr_pop(regs.DE); break;
        case 0xD2: instr_jmp_cond(!get_flag_c()); break;
        // case 0xD3: not implemented
        case 0xD4: instr_call_cond(!get_flag_c()); break;
        case 0xD5: instr_push(regs.DE); break;
        case 0xD6: instr_sub(regs.A); break;

        case 0xD8: instr_ret_cond(get_flag_c()); break;
        case 0xDA: instr_jmp_cond(get_flag_c()); break;
        // case 0xDB: not implemented
        case 0xDC: instr_call_cond(get_flag_c()); break;
        // case 0xDD: not implemented
        case 0xDE: instr_sub(regs.A, true); break;

        case 0xE1: instr_pop(regs.HL); break;
        case 0xE5: instr_push(regs.HL); break;
        case 0xE6: instr_and(regs.A); break;
        case 0xEE: instr_xor(regs.A); break;

        case 0xF1: instr_pop(regs.AF); break;
        case 0xF5: instr_push(regs.AF); break;
        case 0xF6: instr_or(regs.A); break;
        // case 0xFC: not implemented
        // case 0xFD: not implemented
        case 0xFE: instr_cmp(regs.A); break;

        default:
            LOG_ERROR("CPU", "Unknown Instruction: 0x{:02x}", instruction);
            exit(EXIT_FAILURE);
            break;
    }
}

void Cpu::execute_cb_instruction(uint8_t instruction) {
    auto opcode = cb_opcodes[instruction];
    LOG_DEBUG("CPU", "{}", opcode.disassembly);
    increment_cycle(opcode.m_cycles);

    // TODO explicitly cast to Addr for clarity
    switch (instruction) {
        case 0x00: instr_rlc(regs.B); break;
        case 0x01: instr_rlc(regs.C); break;
        case 0x02: instr_rlc(regs.D); break;
        case 0x03: instr_rlc(regs.E); break;
        case 0x04: instr_rlc(regs.H); break;
        case 0x05: instr_rlc(regs.L); break;
        case 0x06: instr_rlc(regs.HL); break;
        case 0x07: instr_rlc(regs.A); break;
        case 0x08: instr_rrc(regs.B); break;
        case 0x09: instr_rrc(regs.C); break;
        case 0x0A: instr_rrc(regs.D); break;
        case 0x0B: instr_rrc(regs.E); break;
        case 0x0C: instr_rrc(regs.H); break;
        case 0x0D: instr_rrc(regs.L); break;
        case 0x0E: instr_rrc(regs.HL); break;
        case 0x0F: instr_rrc(regs.A); break;
        case 0x10: instr_rl(regs.B); break;
        case 0x11: instr_rl(regs.C); break;
        case 0x12: instr_rl(regs.D); break;
        case 0x13: instr_rl(regs.E); break;
        case 0x14: instr_rl(regs.H); break;
        case 0x15: instr_rl(regs.L); break;
        case 0x16: instr_rl(regs.HL); break;
        case 0x17: instr_rl(regs.A); break;
        case 0x18: instr_rr(regs.B); break;
        case 0x19: instr_rr(regs.C); break;
        case 0x1A: instr_rr(regs.D); break;
        case 0x1B: instr_rr(regs.E); break;
        case 0x1C: instr_rr(regs.H); break;
        case 0x1D: instr_rr(regs.L); break;
        case 0x1E: instr_rr(regs.HL); break;
        case 0x1F: instr_rr(regs.A); break;
        case 0x20: instr_sla(regs.B); break;
        case 0x21: instr_sla(regs.C); break;
        case 0x22: instr_sla(regs.D); break;
        case 0x23: instr_sla(regs.E); break;
        case 0x24: instr_sla(regs.H); break;
        case 0x25: instr_sla(regs.L); break;
        case 0x26: instr_sla(regs.HL); break;
        case 0x27: instr_sla(regs.A); break;
        case 0x28: instr_sra(regs.B); break;
        case 0x29: instr_sra(regs.C); break;
        case 0x2A: instr_sra(regs.D); break;
        case 0x2B: instr_sra(regs.E); break;
        case 0x2C: instr_sra(regs.H); break;
        case 0x2D: instr_sra(regs.L); break;
        case 0x2E: instr_sra(regs.HL); break;
        case 0x2F: instr_sra(regs.A); break;
        case 0x30: instr_swap(regs.B); break;
        case 0x31: instr_swap(regs.C); break;
        case 0x32: instr_swap(regs.D); break;
        case 0x33: instr_swap(regs.E); break;
        case 0x34: instr_swap(regs.H); break;
        case 0x35: instr_swap(regs.L); break;
        case 0x36: instr_swap(regs.HL); break;
        case 0x37: instr_swap(regs.A); break;
        case 0x38: instr_srl(regs.B); break;
        case 0x39: instr_srl(regs.C); break;
        case 0x3A: instr_srl(regs.D); break;
        case 0x3B: instr_srl(regs.E); break;
        case 0x3C: instr_srl(regs.H); break;
        case 0x3D: instr_srl(regs.L); break;
        case 0x3E: instr_srl(regs.HL); break;
        case 0x3F: instr_srl(regs.A); break;
        case 0x40: instr_bit(regs.B, 0); break;
        case 0x41: instr_bit(regs.C, 0); break;
        case 0x42: instr_bit(regs.D, 0); break;
        case 0x43: instr_bit(regs.E, 0); break;
        case 0x44: instr_bit(regs.H, 0); break;
        case 0x45: instr_bit(regs.L, 0); break;
        case 0x46: instr_bit(regs.HL, 0); break;
        case 0x47: instr_bit(regs.A, 0); break;
        case 0x48: instr_bit(regs.B, 1); break;
        case 0x49: instr_bit(regs.C, 1); break;
        case 0x4A: instr_bit(regs.D, 1); break;
        case 0x4B: instr_bit(regs.E, 1); break;
        case 0x4C: instr_bit(regs.H, 1); break;
        case 0x4D: instr_bit(regs.L, 1); break;
        case 0x4E: instr_bit(regs.HL, 1); break;
        case 0x4F: instr_bit(regs.A, 1); break;
        case 0x50: instr_bit(regs.B, 2); break;
        case 0x51: instr_bit(regs.C, 2); break;
        case 0x52: instr_bit(regs.D, 2); break;
        case 0x53: instr_bit(regs.E, 2); break;
        case 0x54: instr_bit(regs.H, 2); break;
        case 0x55: instr_bit(regs.L, 2); break;
        case 0x56: instr_bit(regs.HL, 2); break;
        case 0x57: instr_bit(regs.A, 2); break;
        case 0x58: instr_bit(regs.B, 3); break;
        case 0x59: instr_bit(regs.C, 3); break;
        case 0x5A: instr_bit(regs.D, 3); break;
        case 0x5B: instr_bit(regs.E, 3); break;
        case 0x5C: instr_bit(regs.H, 3); break;
        case 0x5D: instr_bit(regs.L, 3); break;
        case 0x5E: instr_bit(regs.HL, 3); break;
        case 0x5F: instr_bit(regs.A, 3); break;
        case 0x60: instr_bit(regs.B, 4); break;
        case 0x61: instr_bit(regs.C, 4); break;
        case 0x62: instr_bit(regs.D, 4); break;
        case 0x63: instr_bit(regs.E, 4); break;
        case 0x64: instr_bit(regs.H, 4); break;
        case 0x65: instr_bit(regs.L, 4); break;
        case 0x66: instr_bit(regs.HL, 4); break;
        case 0x67: instr_bit(regs.A, 4); break;
        case 0x68: instr_bit(regs.B, 5); break;
        case 0x69: instr_bit(regs.C, 5); break;
        case 0x6A: instr_bit(regs.D, 5); break;
        case 0x6B: instr_bit(regs.E, 5); break;
        case 0x6C: instr_bit(regs.H, 5); break;
        case 0x6D: instr_bit(regs.L, 5); break;
        case 0x6E: instr_bit(regs.HL, 5); break;
        case 0x6F: instr_bit(regs.A, 5); break;
        case 0x70: instr_bit(regs.B, 6); break;
        case 0x71: instr_bit(regs.C, 6); break;
        case 0x72: instr_bit(regs.D, 6); break;
        case 0x73: instr_bit(regs.E, 6); break;
        case 0x74: instr_bit(regs.H, 6); break;
        case 0x75: instr_bit(regs.L, 6); break;
        case 0x76: instr_bit(regs.HL, 6); break;
        case 0x77: instr_bit(regs.A, 6); break;
        case 0x78: instr_bit(regs.B, 7); break;
        case 0x79: instr_bit(regs.C, 7); break;
        case 0x7A: instr_bit(regs.D, 7); break;
        case 0x7B: instr_bit(regs.E, 7); break;
        case 0x7C: instr_bit(regs.H, 7); break;
        case 0x7D: instr_bit(regs.L, 7); break;
        case 0x7E: instr_bit(regs.HL, 7); break;
        case 0x7F: instr_bit(regs.A, 7); break;
        case 0x80: instr_res(regs.B, 0); break;
        case 0x81: instr_res(regs.C, 0); break;
        case 0x82: instr_res(regs.D, 0); break;
        case 0x83: instr_res(regs.E, 0); break;
        case 0x84: instr_res(regs.H, 0); break;
        case 0x85: instr_res(regs.L, 0); break;
        case 0x86: instr_res(regs.HL, 0); break;
        case 0x87: instr_res(regs.A, 0); break;
        case 0x88: instr_res(regs.B, 1); break;
        case 0x89: instr_res(regs.C, 1); break;
        case 0x8A: instr_res(regs.D, 1); break;
        case 0x8B: instr_res(regs.E, 1); break;
        case 0x8C: instr_res(regs.H, 1); break;
        case 0x8D: instr_res(regs.L, 1); break;
        case 0x8E: instr_res(regs.HL, 1); break;
        case 0x8F: instr_res(regs.A, 1); break;
        case 0x90: instr_res(regs.B, 2); break;
        case 0x91: instr_res(regs.C, 2); break;
        case 0x92: instr_res(regs.D, 2); break;
        case 0x93: instr_res(regs.E, 2); break;
        case 0x94: instr_res(regs.H, 2); break;
        case 0x95: instr_res(regs.L, 2); break;
        case 0x96: instr_res(regs.HL, 2); break;
        case 0x97: instr_res(regs.A, 2); break;
        case 0x98: instr_res(regs.B, 3); break;
        case 0x99: instr_res(regs.C, 3); break;
        case 0x9A: instr_res(regs.D, 3); break;
        case 0x9B: instr_res(regs.E, 3); break;
        case 0x9C: instr_res(regs.H, 3); break;
        case 0x9D: instr_res(regs.L, 3); break;
        case 0x9E: instr_res(regs.HL, 3); break;
        case 0x9F: instr_res(regs.A, 3); break;
        case 0xA0: instr_res(regs.B, 4); break;
        case 0xA1: instr_res(regs.C, 4); break;
        case 0xA2: instr_res(regs.D, 4); break;
        case 0xA3: instr_res(regs.E, 4); break;
        case 0xA4: instr_res(regs.H, 4); break;
        case 0xA5: instr_res(regs.L, 4); break;
        case 0xA6: instr_res(regs.HL, 4); break;
        case 0xA7: instr_res(regs.A, 4); break;
        case 0xA8: instr_res(regs.B, 5); break;
        case 0xA9: instr_res(regs.C, 5); break;
        case 0xAA: instr_res(regs.D, 5); break;
        case 0xAB: instr_res(regs.E, 5); break;
        case 0xAC: instr_res(regs.H, 5); break;
        case 0xAD: instr_res(regs.L, 5); break;
        case 0xAE: instr_res(regs.HL, 5); break;
        case 0xAF: instr_res(regs.A, 5); break;
        case 0xB0: instr_res(regs.B, 6); break;
        case 0xB1: instr_res(regs.C, 6); break;
        case 0xB2: instr_res(regs.D, 6); break;
        case 0xB3: instr_res(regs.E, 6); break;
        case 0xB4: instr_res(regs.H, 6); break;
        case 0xB5: instr_res(regs.L, 6); break;
        case 0xB6: instr_res(regs.HL, 6); break;
        case 0xB7: instr_res(regs.A, 6); break;
        case 0xB8: instr_res(regs.B, 7); break;
        case 0xB9: instr_res(regs.C, 7); break;
        case 0xBA: instr_res(regs.D, 7); break;
        case 0xBB: instr_res(regs.E, 7); break;
        case 0xBC: instr_res(regs.H, 7); break;
        case 0xBD: instr_res(regs.L, 7); break;
        case 0xBE: instr_res(regs.HL, 7); break;
        case 0xBF: instr_res(regs.A, 7); break;
        case 0xC0: instr_set(regs.B, 0); break;
        case 0xC1: instr_set(regs.C, 0); break;
        case 0xC2: instr_set(regs.D, 0); break;
        case 0xC3: instr_set(regs.E, 0); break;
        case 0xC4: instr_set(regs.H, 0); break;
        case 0xC5: instr_set(regs.L, 0); break;
        case 0xC6: instr_set(regs.HL, 0); break;
        case 0xC7: instr_set(regs.A, 0); break;
        case 0xC8: instr_set(regs.B, 1); break;
        case 0xC9: instr_set(regs.C, 1); break;
        case 0xCA: instr_set(regs.D, 1); break;
        case 0xCB: instr_set(regs.E, 1); break;
        case 0xCC: instr_set(regs.H, 1); break;
        case 0xCD: instr_set(regs.L, 1); break;
        case 0xCE: instr_set(regs.HL, 1); break;
        case 0xCF: instr_set(regs.A, 1); break;
        case 0xD0: instr_set(regs.B, 2); break;
        case 0xD1: instr_set(regs.C, 2); break;
        case 0xD2: instr_set(regs.D, 2); break;
        case 0xD3: instr_set(regs.E, 2); break;
        case 0xD4: instr_set(regs.H, 2); break;
        case 0xD5: instr_set(regs.L, 2); break;
        case 0xD6: instr_set(regs.HL, 2); break;
        case 0xD7: instr_set(regs.A, 2); break;
        case 0xD8: instr_set(regs.B, 3); break;
        case 0xD9: instr_set(regs.C, 3); break;
        case 0xDA: instr_set(regs.D, 3); break;
        case 0xDB: instr_set(regs.E, 3); break;
        case 0xDC: instr_set(regs.H, 3); break;
        case 0xDD: instr_set(regs.L, 3); break;
        case 0xDE: instr_set(regs.HL, 3); break;
        case 0xDF: instr_set(regs.A, 3); break;
        case 0xE0: instr_set(regs.B, 4); break;
        case 0xE1: instr_set(regs.C, 4); break;
        case 0xE2: instr_set(regs.D, 4); break;
        case 0xE3: instr_set(regs.E, 4); break;
        case 0xE4: instr_set(regs.H, 4); break;
        case 0xE5: instr_set(regs.L, 4); break;
        case 0xE6: instr_set(regs.HL, 4); break;
        case 0xE7: instr_set(regs.A, 4); break;
        case 0xE8: instr_set(regs.B, 5); break;
        case 0xE9: instr_set(regs.C, 5); break;
        case 0xEA: instr_set(regs.D, 5); break;
        case 0xEB: instr_set(regs.E, 5); break;
        case 0xEC: instr_set(regs.H, 5); break;
        case 0xED: instr_set(regs.L, 5); break;
        case 0xEE: instr_set(regs.HL, 5); break;
        case 0xEF: instr_set(regs.A, 5); break;
        case 0xF0: instr_set(regs.B, 6); break;
        case 0xF1: instr_set(regs.C, 6); break;
        case 0xF2: instr_set(regs.D, 6); break;
        case 0xF3: instr_set(regs.E, 6); break;
        case 0xF4: instr_set(regs.H, 6); break;
        case 0xF5: instr_set(regs.L, 6); break;
        case 0xF6: instr_set(regs.HL, 6); break;
        case 0xF7: instr_set(regs.A, 6); break;
        case 0xF8: instr_set(regs.B, 7); break;
        case 0xF9: instr_set(regs.C, 7); break;
        case 0xFA: instr_set(regs.D, 7); break;
        case 0xFB: instr_set(regs.E, 7); break;
        case 0xFC: instr_set(regs.H, 7); break;
        case 0xFD: instr_set(regs.L, 7); break;
        case 0xFE: instr_set(regs.HL, 7); break;
        case 0xFF: instr_set(regs.A, 7); break;

        default:
            LOG_ERROR("CPU", "Unknown Instruction: 0x{:02x}", instruction);
            exit(EXIT_FAILURE);
            break;
    }
}
