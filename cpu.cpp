
#include "cpu.h"
#include <iostream>
#include <iomanip>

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
