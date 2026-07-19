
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

// TODO validate this ordering
uint16_t Cpu::fetch_instruction_word() {
    uint8_t byte_low = _memory.read_byte(regs.PC++);
    uint8_t byte_high = _memory.read_byte(regs.PC++);
    return (byte_high << 8) | byte_low;
}

uint8_t Cpu::fetch_instruction_byte() {
    return _memory.read_byte(regs.PC++);
}

// TODO set status flags
void Cpu::dec_reg(uint8_t& reg) {
    reg--;
    LOG_DEBUG("CPU", "DEC {}", regs.get_reg_name(reg));
    increment_cycle();
}

// TODO set status flags
void Cpu::inc_reg(uint8_t& reg) {
    reg++;
    LOG_DEBUG("CPU", "INC {}", regs.get_reg_name(reg));
    increment_cycle();
}

// TODO set status flags
void Cpu::inc_reg_pair(uint16_t& reg_pair) {
    reg_pair++;
    LOG_DEBUG("CPU", "INC {}", regs.get_reg_pair_name(reg_pair));
    increment_cycle(2);
}

void Cpu::increment_cycle(uint64_t n_cycles) {
    _cycle += n_cycles;
}

void Cpu::load_byte(uint8_t& reg) {
    auto byte = fetch_instruction_byte();
    LOG_DEBUG("CPU", "LD {},0x{:02x}", regs.get_reg_name(reg), byte);
    reg = byte;
    increment_cycle(2);
}

void Cpu::load_word(uint16_t& reg_pair) {
    auto word = fetch_instruction_word();
    LOG_DEBUG("CPU", "LD {},0x{:04x}", regs.get_reg_pair_name(reg_pair), word);
    reg_pair = word;
    increment_cycle(3);
}

void Cpu::execute_instruction(uint8_t instruction) {
    switch (instruction) {
    case 0x00: LOG_DEBUG("CPU", "NOP"); increment_cycle(); break;
    case 0x01: load_word(regs.BC); break;
    case 0x02: break; // TODO
    case 0x03: inc_reg_pair(regs.BC); break;
    case 0x04: inc_reg(regs.B); break;
    case 0x05: dec_reg(regs.B); break;
    case 0x06: load_byte(regs.B); break;
    case 0x07: break; // TODO

    default:
        LOG_ERROR("CPU", "Unknown Instruction: 0x{:02x}", instruction);
        exit(EXIT_FAILURE);
        break;
    }
}
