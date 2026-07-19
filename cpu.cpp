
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
        case 0x02: load_reg_to_addr(regs.BC, regs.A);
        case 0x03: inc_reg_pair(regs.BC); break;
        case 0x04: inc_reg(regs.B); break;
        case 0x05: dec_reg(regs.B); break;
        case 0x06: load_byte_to_reg(regs.B); break;
        case 0x07: break; // TODO
        case 0x08: break; // TODO
        case 0x09: add_reg_pairs(regs.HL, regs.BC);
        case 0x0A: load_addr_to_reg(regs.A, regs.BC);
        case 0x0B: dec_reg_pair(regs.BC); break;
        case 0x0C: inc_reg(regs.C); break;
        case 0x0D: dec_reg(regs.C); break;
        case 0x0E: load_byte_to_reg(regs.C); break;
        case 0x0F: break; // TODO

        case 0x10: break; // TODO
        case 0x11: load_word_to_reg_pair(regs.DE); break;
        case 0x12: load_reg_to_addr(regs.DE, regs.A);
        case 0x13: inc_reg_pair(regs.DE); break;
        case 0x14: inc_reg(regs.D); break;
        case 0x15: dec_reg(regs.D); break;
        case 0x16: load_byte_to_reg(regs.D); break;
        case 0x17: break; // TODO
        case 0x18: break; // TODO
        case 0x19: add_reg_pairs(regs.HL, regs.DE);
        case 0x1A: load_addr_to_reg(regs.A, regs.DE);
        case 0x1B: dec_reg_pair(regs.DE); break;
        case 0x1C: inc_reg(regs.E); break;
        case 0x1D: dec_reg(regs.E); break;
        case 0x1E: load_byte_to_reg(regs.E); break;
        case 0x1F: break; // TODO

        default:
            LOG_ERROR("CPU", "Unknown Instruction: 0x{:02x}", instruction);
            exit(EXIT_FAILURE);
            break;
    }
}
