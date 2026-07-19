
#include "cpu.h"
#include "logger.h"
#include <iostream>
#include <iomanip>

Cpu::Cpu(Memory& memory) : _memory(memory) {}

void Cpu::tick() {
    // fetch
    auto instruction = fetch_instruction_byte();

    // decode/execute
    decode_and_execute(instruction);

}

void Cpu::decode_and_execute(uint8_t instruction) {
    switch (instruction) {
        case 0x00:
            LOG_DEBUG("CPU", "NOP");
            ++_cycle;
            break;
        default:
            LOG_ERROR("CPU", "Unknown Instruction: 0x{:02x}", instruction);
            exit(EXIT_FAILURE);
            break;
    }
}

uint8_t Cpu::fetch_instruction_byte() {
    return _memory.read_byte(regs.PC++);
}

std::ostream& operator<<(std::ostream& os, const Registers& regs) {
    std::ios_base::fmtflags original_flags = os.flags();

    os << std::hex << std::uppercase << std::setfill('0');
    os << "A:  0x" << std::setw(2) << static_cast<int>(regs.A) << std::endl;
    os << "F:  0x" << std::setw(2) << static_cast<int>(regs.F) << std::endl;
    os << "B:  0x" << std::setw(2) << static_cast<int>(regs.B) << std::endl;
    os << "C:  0x" << std::setw(2) << static_cast<int>(regs.C) << std::endl;
    os << "D:  0x" << std::setw(2) << static_cast<int>(regs.D) << std::endl;
    os << "E:  0x" << std::setw(2) << static_cast<int>(regs.E) << std::endl;
    os << "H:  0x" << std::setw(2) << static_cast<int>(regs.H) << std::endl;
    os << "L:  0x" << std::setw(2) << static_cast<int>(regs.L) << std::endl;
    os << "SP: 0x" << std::setw(4) << static_cast<int>(regs.SP) << std::endl;
    os << "PC: 0x" << std::setw(4) << static_cast<int>(regs.PC) << std::endl;

    os.flags(original_flags);
    return os;
}

std::ostream& operator<<(std::ostream& os, const Cpu& cpu) {
    os << cpu.regs;
    return os;
}
