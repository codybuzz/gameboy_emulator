
#include "cpu.h"
#include "logger.h"
#include <iostream>

Cpu::Cpu(Memory& memory) : _memory(memory) {}

void Cpu::tick() {
    // fetch
    auto instruction = fetch_instruction_byte();

    // decode/execute
    execute_instruction(instruction);

}

std::ostream& operator<<(std::ostream& os, const Cpu& cpu) {
    os << cpu.regs;
    return os;
}

void Cpu::add_reg_pairs(uint16_t& dst, uint16_t& src) {
    dst += src;

    set_flag_n(false);
    set_flag_h((dst & 0x0FFF) < (src & 0x0FFF));
    set_flag_c(dst < src);

    LOG_DEBUG("CPU", "ADD {},{}", regs.get_reg_pair_name(dst), regs.get_reg_pair_name(src));
    increment_cycle(2);
}

void Cpu::dec_reg(uint8_t& reg) {
    reg--;

    set_flag_z(reg == 0);
    set_flag_n(true);
    set_flag_h((reg & 0x0F) == 0x0F);

    LOG_DEBUG("CPU", "DEC {}", regs.get_reg_name(reg));
    increment_cycle();
}

void Cpu::dec_reg_pair(uint16_t& reg_pair) {
    reg_pair--;

    LOG_DEBUG("CPU", "DEC {}", regs.get_reg_pair_name(reg_pair));
    increment_cycle(2);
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

void Cpu::inc_reg(uint8_t& reg) {
    reg++;

    set_flag_z(reg == 0);
    set_flag_n(false);
    set_flag_h(!(reg & 0x0F));

    LOG_DEBUG("CPU", "INC {}", regs.get_reg_name(reg));
    increment_cycle();
}

void Cpu::inc_reg_pair(uint16_t& reg_pair) {
    reg_pair++;

    LOG_DEBUG("CPU", "INC {}", regs.get_reg_pair_name(reg_pair));
    increment_cycle(2);
}

void Cpu::increment_cycle(uint64_t n_cycles) {
    _cycle += n_cycles;
}

void Cpu::load_addr_to_reg(uint8_t& reg, uint16_t& addr) {
    reg = _memory.read_byte(addr);

    LOG_DEBUG("CPU", "LD {},[0x{:04x}]", regs.get_reg_name(reg), addr);
    increment_cycle(2);
}

void Cpu::load_byte_to_reg(uint8_t& reg) {
    reg = fetch_instruction_byte();

    LOG_DEBUG("CPU", "LD {},0x{:02x}", regs.get_reg_name(reg), reg);
    increment_cycle(2);
}

void Cpu::load_reg_to_addr(uint16_t& addr, uint8_t& reg) {
    _memory.write_byte(addr, reg);

    LOG_DEBUG("CPU", "LD [0x{:04x}],{}", addr, regs.get_reg_name(reg));
    increment_cycle(2);
}

void Cpu::load_reg_to_reg(uint8_t& dst, uint8_t& src) {
    dst = src;

    LOG_DEBUG("CPU", "LD {},{}", regs.get_reg_name(dst), regs.get_reg_name(src));
    increment_cycle();
}

void Cpu::load_word_to_reg_pair(uint16_t& reg_pair) {
    reg_pair = fetch_instruction_word();

    LOG_DEBUG("CPU", "LD {},0x{:04x}", regs.get_reg_pair_name(reg_pair), reg_pair);
    increment_cycle(3);
}

void Cpu::set_bit(uint8_t& reg, uint8_t idx, bool value) {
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
    switch (instruction) {
        case 0x00: LOG_DEBUG("CPU", "NOP"); increment_cycle(); break;
        case 0x01: load_word_to_reg_pair(regs.BC); break;
        case 0x02: load_reg_to_addr(regs.BC, regs.A); break;
        case 0x03: inc_reg_pair(regs.BC); break;
        case 0x04: inc_reg(regs.B); break;
        case 0x05: dec_reg(regs.B); break;
        case 0x06: load_byte_to_reg(regs.B); break;
        case 0x07: break; // TODO
        case 0x08: break; // TODO
        case 0x09: add_reg_pairs(regs.HL, regs.BC); break;
        case 0x0A: load_addr_to_reg(regs.A, regs.BC); break;
        case 0x0B: dec_reg_pair(regs.BC); break;
        case 0x0C: inc_reg(regs.C); break;
        case 0x0D: dec_reg(regs.C); break;
        case 0x0E: load_byte_to_reg(regs.C); break;
        case 0x0F: break; // TODO
        case 0x10: break; // TODO
        case 0x11: load_word_to_reg_pair(regs.DE); break;
        case 0x12: load_reg_to_addr(regs.DE, regs.A); break;
        case 0x13: inc_reg_pair(regs.DE); break;
        case 0x14: inc_reg(regs.D); break;
        case 0x15: dec_reg(regs.D); break;
        case 0x16: load_byte_to_reg(regs.D); break;
        case 0x17: break; // TODO
        case 0x18: break; // TODO
        case 0x19: add_reg_pairs(regs.HL, regs.DE); break;
        case 0x1A: load_addr_to_reg(regs.A, regs.DE); break;
        case 0x1B: dec_reg_pair(regs.DE); break;
        case 0x1C: inc_reg(regs.E); break;
        case 0x1D: dec_reg(regs.E); break;
        case 0x1E: load_byte_to_reg(regs.E); break;
        case 0x1F: break; // TODO

        case 0x40: load_reg_to_reg(regs.B, regs.B); break;
        case 0x41: load_reg_to_reg(regs.B, regs.C); break;
        case 0x42: load_reg_to_reg(regs.B, regs.D); break;
        case 0x43: load_reg_to_reg(regs.B, regs.E); break;
        case 0x44: load_reg_to_reg(regs.B, regs.H); break;
        case 0x45: load_reg_to_reg(regs.B, regs.L); break;
        case 0x46: load_addr_to_reg(regs.B, regs.HL); break;
        case 0x47: load_reg_to_reg(regs.B, regs.A); break;
        case 0x48: load_reg_to_reg(regs.C, regs.B); break;
        case 0x49: load_reg_to_reg(regs.C, regs.C); break;
        case 0x4A: load_reg_to_reg(regs.C, regs.D); break;
        case 0x4B: load_reg_to_reg(regs.C, regs.E); break;
        case 0x4C: load_reg_to_reg(regs.C, regs.H); break;
        case 0x4D: load_reg_to_reg(regs.C, regs.L); break;
        case 0x4E: load_addr_to_reg(regs.C, regs.HL); break;
        case 0x4F: load_reg_to_reg(regs.C, regs.A); break;
        case 0x50: load_reg_to_reg(regs.D, regs.B); break;
        case 0x51: load_reg_to_reg(regs.D, regs.C); break;
        case 0x52: load_reg_to_reg(regs.D, regs.D); break;
        case 0x53: load_reg_to_reg(regs.D, regs.E); break;
        case 0x54: load_reg_to_reg(regs.D, regs.H); break;
        case 0x55: load_reg_to_reg(regs.D, regs.L); break;
        case 0x56: load_addr_to_reg(regs.D, regs.HL); break;
        case 0x57: load_reg_to_reg(regs.D, regs.A); break;
        case 0x58: load_reg_to_reg(regs.E, regs.B); break;
        case 0x59: load_reg_to_reg(regs.E, regs.C); break;
        case 0x5A: load_reg_to_reg(regs.E, regs.D); break;
        case 0x5B: load_reg_to_reg(regs.E, regs.E); break;
        case 0x5C: load_reg_to_reg(regs.E, regs.H); break;
        case 0x5D: load_reg_to_reg(regs.E, regs.L); break;
        case 0x5E: load_addr_to_reg(regs.E, regs.HL); break;
        case 0x5F: load_reg_to_reg(regs.E, regs.A); break;
        case 0x60: load_reg_to_reg(regs.H, regs.B); break;
        case 0x61: load_reg_to_reg(regs.H, regs.C); break;
        case 0x62: load_reg_to_reg(regs.H, regs.D); break;
        case 0x63: load_reg_to_reg(regs.H, regs.E); break;
        case 0x64: load_reg_to_reg(regs.H, regs.H); break;
        case 0x65: load_reg_to_reg(regs.H, regs.L); break;
        case 0x66: load_addr_to_reg(regs.H, regs.HL); break;
        case 0x67: load_reg_to_reg(regs.H, regs.A); break;
        case 0x68: load_reg_to_reg(regs.L, regs.B); break;
        case 0x69: load_reg_to_reg(regs.L, regs.C); break;
        case 0x6A: load_reg_to_reg(regs.L, regs.D); break;
        case 0x6B: load_reg_to_reg(regs.L, regs.E); break;
        case 0x6C: load_reg_to_reg(regs.L, regs.H); break;
        case 0x6D: load_reg_to_reg(regs.L, regs.L); break;
        case 0x6E: load_addr_to_reg(regs.L, regs.HL); break;
        case 0x6F: load_reg_to_reg(regs.L, regs.A); break;
        case 0x70: load_reg_to_addr(regs.HL, regs.B); break;
        case 0x71: load_reg_to_addr(regs.HL, regs.C); break;
        case 0x72: load_reg_to_addr(regs.HL, regs.D); break;
        case 0x73: load_reg_to_addr(regs.HL, regs.E); break;
        case 0x74: load_reg_to_addr(regs.HL, regs.H); break;
        case 0x75: load_reg_to_addr(regs.HL, regs.L); break;
        case 0x76: break; // TODO
        case 0x77: load_reg_to_addr(regs.HL, regs.A); break;
        case 0x78: load_reg_to_reg(regs.A, regs.B); break;
        case 0x79: load_reg_to_reg(regs.A, regs.C); break;
        case 0x7A: load_reg_to_reg(regs.A, regs.D); break;
        case 0x7B: load_reg_to_reg(regs.A, regs.E); break;
        case 0x7C: load_reg_to_reg(regs.A, regs.H); break;
        case 0x7D: load_reg_to_reg(regs.A, regs.L); break;
        case 0x7E: load_addr_to_reg(regs.A, regs.HL); break;
        case 0x7F: load_reg_to_reg(regs.A, regs.A); break;

        default:
            LOG_ERROR("CPU", "Unknown Instruction: 0x{:02x}", instruction);
            exit(EXIT_FAILURE);
            break;
    }
}
