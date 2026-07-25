
#include "cpu.h"
#include <iostream>
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

bool run_test(const json& test_case, Cpu& cpu, Memory& memory) {
    memory.reset();
    for (const auto& item : test_case["initial"]["ram"]) {
        uint16_t addr = item[0];
        uint8_t val = item[1];
        memory.write_byte(val, addr);
    }

    cpu.regs.SP = test_case["initial"]["sp"];
    cpu.regs.PC = test_case["initial"]["pc"];
    cpu.regs.A = test_case["initial"]["a"];
    cpu.regs.B = test_case["initial"]["b"];
    cpu.regs.C = test_case["initial"]["c"];
    cpu.regs.D = test_case["initial"]["d"];
    cpu.regs.E = test_case["initial"]["e"];
    cpu.regs.F = test_case["initial"]["f"];
    cpu.regs.H = test_case["initial"]["h"];
    cpu.regs.L = test_case["initial"]["l"];

    cpu.tick();

    if (cpu.regs.SP != test_case["initial"]["sp"])
        return false;
    if (cpu.regs.PC != test_case["initial"]["pc"])
        return false;
    if (cpu.regs.A != test_case["initial"]["a"])
        return false;
    if (cpu.regs.B != test_case["initial"]["b"])
        return false;
    if (cpu.regs.C != test_case["initial"]["c"])
        return false;
    if (cpu.regs.D != test_case["initial"]["d"])
        return false;
    if (cpu.regs.E != test_case["initial"]["e"])
        return false;
    if (cpu.regs.F != test_case["initial"]["f"])
        return false;
    if (cpu.regs.H != test_case["initial"]["h"])
        return false;
    if (cpu.regs.L != test_case["initial"]["l"])
        return false;

    return true;
}

int main(int argc, char** argv) {
    Memory memory;
    Cpu cpu(memory);

    if (argc < 2) {
        std::cerr << "Error: Please provide a test file.\n";
        return 1;
    }

    std::ifstream test_file(argv[1]);
    if (!test_file.is_open()) {
        std::cerr << "Error: Could not open the file " << argv[1] << "\n";
        return 1;
    }

    json tests;
    test_file >> tests;

    for (const auto& test_case : tests) {
        if (!run_test(test_case, cpu, memory)) {
            std::cout << "Test Failed!" << std::endl;
            return 1;
        }
    }

    test_file.close();

    std::cout << "Test Success!" << std::endl;
    return 0;
}
