
#include "registers.h"
#include <iomanip>

std::string_view Registers::get_reg_name(uint8_t& reg) const {
    const auto offset = reinterpret_cast<uintptr_t>(&reg) - reinterpret_cast<uintptr_t>(&_data[0]);

    switch (offset) {
        case 0: return "F";
        case 1: return "A";
        case 2: return "C";
        case 3: return "B";
        case 4: return "E";
        case 5: return "D";
        case 6: return "L";
        case 7: return "H";
        default: return "Unknown Register";
    }
}

std::string_view Registers::get_reg_pair_name(uint16_t& reg_pair) const {
    const auto offset = reinterpret_cast<uintptr_t>(&reg_pair) - reinterpret_cast<uintptr_t>(&_data[0]);

    switch (offset) {
        case 0: return "AF";
        case 2: return "BC";
        case 4: return "DE";
        case 6: return "HL";
        case 8: return "SP";
        case 10: return "PC";
        default: return "Unknown Register";
    }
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

