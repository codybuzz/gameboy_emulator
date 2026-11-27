#ifndef _REGISTERS_H
#define _REGISTERS_H

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

class Reg8 {
public:
    Reg8(std::string_view name, uint8_t& ref) : _name(name), _ref(ref) {}

    operator uint8_t() const { return _ref; }

    Reg8& operator=(uint8_t v)        { _ref = v; return *this; }
    Reg8& operator=(const Reg8& other) { _ref = other._ref; return *this; }
    Reg8& operator+=(uint8_t v) { _ref += v; return *this; }
    Reg8& operator-=(uint8_t v) { _ref -= v; return *this; }
    Reg8& operator&=(uint8_t v) { _ref &= v; return *this; }
    Reg8& operator|=(uint8_t v) { _ref |= v; return *this; }
    Reg8& operator^=(uint8_t v) { _ref ^= v; return *this; }
    Reg8& operator++()    { ++_ref; return *this; }
    uint8_t operator++(int) { uint8_t old = _ref; ++_ref; return old; }
    Reg8& operator--()    { --_ref; return *this; }
    uint8_t operator--(int) { uint8_t old = _ref; --_ref; return old; }

    std::string_view name() const { return _name; }
    uint8_t value() const { return _ref; }

    friend std::ostream& operator<<(std::ostream& os, const Reg8& r) {
        return os << r._name << "=" << static_cast<int>(r._ref);
    }

private:
    std::string_view _name;
    uint8_t& _ref;
};

class Reg16 {
public:
    Reg16(std::string_view name, uint8_t& hi, uint8_t& lo) : _name(name), _hi(hi), _lo(lo) {}

    operator uint16_t() const {
        return (static_cast<uint16_t>(_hi) << 8) | _lo;
    }

    Reg16& operator=(uint16_t v) {
        _hi = static_cast<uint8_t>(v >> 8);
        _lo = static_cast<uint8_t>(v & 0xFF);
        return *this;
    }
    Reg16& operator=(const Reg16& other) {
        _hi = other._hi;
        _lo = other._lo;
        return *this;
    }
    Reg16& operator+=(uint16_t v) { return *this = static_cast<uint16_t>(*this) + v; }
    Reg16& operator-=(uint16_t v) { return *this = static_cast<uint16_t>(*this) - v; }
    Reg16& operator&=(uint16_t v) { return *this = static_cast<uint16_t>(*this) & v; }
    Reg16& operator|=(uint16_t v) { return *this = static_cast<uint16_t>(*this) | v; }
    Reg16& operator^=(uint16_t v) { return *this = static_cast<uint16_t>(*this) ^ v; }
    Reg16& operator++()    { return *this += 1; }
    uint16_t operator++(int) { uint16_t old = *this; *this += 1; return old; }
    Reg16& operator--()    { return *this -= 1; }
    uint16_t operator--(int) { uint16_t old = *this; *this -= 1; return old; }

    std::string_view name() const { return _name; }
    uint16_t value() const { return static_cast<uint16_t>(*this); }

    friend std::ostream& operator<<(std::ostream& os, const Reg16& r) {
        return os << r._name << "=" << static_cast<uint16_t>(r);
    }

private:
    std::string_view _name;
    uint8_t& _hi;
    uint8_t& _lo;
};

class Registers {
private:
    std::array<uint8_t, 12> _data{};

public:
    Registers() = default;

    friend std::ostream& operator<<(std::ostream& os, const Registers& regs) {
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

    bool operator==(const Registers& other) const {
        return (this->_data == other._data);
    }

    // byte registers
    Reg8 A{"A", _data[1]};
    Reg8 F{"F", _data[0]};
    Reg8 B{"B", _data[3]};
    Reg8 C{"C", _data[2]};
    Reg8 D{"D", _data[5]};
    Reg8 E{"E", _data[4]};
    Reg8 H{"H", _data[7]};
    Reg8 L{"L", _data[6]};

    // word registers
    Reg16 AF{"AF", _data[1], _data[0]};
    Reg16 BC{"BC", _data[3], _data[2]};
    Reg16 DE{"DE", _data[5], _data[4]};
    Reg16 HL{"HL", _data[7], _data[6]};
    Reg16 SP{"SP", _data[9], _data[8]};
    Reg16 PC{"PC", _data[11], _data[10]};
};

#endif // _REGISTERS_H
