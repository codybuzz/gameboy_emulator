
#include "cpu.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void _init_memory(const json& state_json, Memory& memory) {
    memory.reset();
    for (const auto& item : state_json["ram"]) {
        uint16_t addr = item[0];
        uint8_t val = item[1];
        memory.write_byte(addr, val);
    }
}

void _init_cpu(const json& state_json, Cpu& cpu) {
    cpu.regs.SP = state_json["sp"];
    cpu.regs.PC = state_json["pc"];
    cpu.regs.A = state_json["a"];
    cpu.regs.B = state_json["b"];
    cpu.regs.C = state_json["c"];
    cpu.regs.D = state_json["d"];
    cpu.regs.E = state_json["e"];
    cpu.regs.F = state_json["f"];
    cpu.regs.H = state_json["h"];
    cpu.regs.L = state_json["l"];
}

bool run_test(const json& test_case, unsigned idx) {
    bool test_passed = true;

    Memory memory;
    _init_memory(test_case["initial"], memory);
    Cpu cpu(memory);
    _init_cpu(test_case["initial"], cpu);

    cpu.tick();

    Memory expected_memory;
    _init_memory(test_case["final"], expected_memory);
    Cpu expected_cpu(expected_memory);
    _init_cpu(test_case["final"], expected_cpu);

    if (memory != expected_memory) {
        test_passed = false;
        std::cout << "Memory Mismatch!" << std::endl;
    }

    if (cpu.regs != expected_cpu.regs) {
        test_passed = false;
        std::cout << "CPU Mismatch!\nTested:\n" << cpu << "\nExpected:\n" << expected_cpu << std::endl;
    }

    if (!test_passed) {
        std::cout << "Test " << idx <<" Failed:\n" << test_case << std::endl << std::endl;
        std::cout << "-----------------------------------------------------" << std::endl;
    }

    return test_passed;
}

int main(int argc, char** argv) {
    std::optional<int> test_idx_to_run = std::nullopt;
    if (argc < 2) {
        std::cerr << "Error: Please provide a test file.\n";
        return 1;
    } else if (argc > 2) {
        try {
            test_idx_to_run = std::stoi(argv[2]);
        }
        catch (const std::invalid_argument& e) {
            std::cerr << "Invalid test idx: " << e.what() << "\n";
        }
    }

    std::ifstream test_file(argv[1]);
    if (!test_file.is_open()) {
        std::cerr << "Error: Could not open the file " << argv[1] << "\n";
        return 1;
    }

    json tests;
    test_file >> tests;

    unsigned test_idx = 0;
    unsigned passed_tests = 0;
    if (test_idx_to_run) {
        auto test_case = tests[test_idx_to_run.value()];
        passed_tests = static_cast<unsigned>(run_test(test_case, test_idx_to_run.value()));
        test_idx = 1;
    } else {
        for (const auto& test_case : tests) {
            if (run_test(test_case, test_idx)) {
                ++passed_tests;
            }
            ++test_idx;
        }
    }
    test_file.close();

    std::cout << "Test Finished for opcode file " << argv[1] << std::endl;
    std::cout << "Results: " << passed_tests << "/" << test_idx << std::endl;

    return (passed_tests == test_idx) ? 0 : 1;
}
