
#include "cpu.h"
#include <logger.h>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <set>

using json = nlohmann::json;

constexpr const char* DEFAULT_OPCODE_DIR = "opcode_tests/v1";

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

bool run_test(const json& test_case, unsigned idx, bool verbose = false) {

    if (verbose) {
        std::cout << "Running test " << idx << ":\n" << test_case.dump() << std::endl;
    }

    bool test_passed = true;

    GenericMemory memory{};
    _init_memory(test_case["initial"], memory);
    Cpu cpu(memory);
    _init_cpu(test_case["initial"], cpu);

    for ([[maybe_unused]] const auto& cycle : test_case["cycles"]) {
        cpu.tick();
    }

    GenericMemory expected_memory{};
    _init_memory(test_case["final"], expected_memory);
    Cpu expected_cpu(expected_memory);
    _init_cpu(test_case["final"], expected_cpu);

    if (memory != expected_memory) {
        test_passed = false;
        if (verbose) {
            std::cout << "Memory Mismatch!" << std::endl;
        }
    }

    if (cpu.regs != expected_cpu.regs) {
        test_passed = false;
        if (verbose) {
            std::cout << "CPU Mismatch!\nTested:\n" << cpu << "\nExpected:\n" << expected_cpu << std::endl;
        }
    }

    // TODO: check rest of cpu - i.e. interupts...

    if (!test_passed && verbose) {
        std::cout << "Test " << idx <<" Failed:\n" << test_case << std::endl << std::endl;
        std::cout << "-----------------------------------------------------" << std::endl;
    }

    return test_passed;
}

// Parses strings like "5", "1..10", or "1..10,20,35..40" into a set of indices.
// Returns std::nullopt if parsing fails.
std::optional<std::set<unsigned>> parse_test_indices(const std::string& spec) {
    std::set<unsigned> indices;
    std::stringstream ss(spec);
    std::string token;

    while (std::getline(ss, token, ',')) {
        if (token.empty()) continue;
        auto range_pos = token.find("..");
        try {
            if (range_pos != std::string::npos) {
                unsigned start = static_cast<unsigned>(std::stoul(token.substr(0, range_pos)));
                unsigned end   = static_cast<unsigned>(std::stoul(token.substr(range_pos + 2)));
                if (start > end) {
                    std::cerr << "Invalid range (start > end): " << token << "\n";
                    return std::nullopt;
                }
                for (unsigned i = start; i <= end; ++i) indices.insert(i);
            } else {
                indices.insert(static_cast<unsigned>(std::stoul(token)));
            }
        } catch (const std::exception&) {
            std::cerr << "Invalid test index token: " << token << "\n";
            return std::nullopt;
        }
    }
    return indices;
}

// Collects all .json test files in the default directory.
std::vector<std::filesystem::path> get_default_test_files() {
    std::vector<std::filesystem::path> files;
    auto default_path = std::filesystem::path(__FILE__).parent_path() / DEFAULT_OPCODE_DIR;
    if (!std::filesystem::exists(default_path) || !std::filesystem::is_directory(default_path)) {
        std::cerr << "Error: Default test directory '" << default_path << "' not found.\n";
        return files;
    }
    for (const auto& entry : std::filesystem::directory_iterator(default_path)) {
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            files.push_back(entry.path());
        }
    }
    std::sort(files.begin(), files.end());
    return files;
}

// Runs all requested tests in one file; returns {passed, total}.
std::pair<unsigned, unsigned> run_tests_in_file(const std::filesystem::path& path,
                                                const std::optional<std::set<unsigned>>& indices_to_run,
                                                bool print_results = false,
                                                bool verbose = false) {
    std::ifstream test_file(path);
    if (!test_file.is_open()) {
        std::cerr << "Error: Could not open the file " << path << "\n";
        return {0, 0};
    }

    json tests;
    test_file >> tests;
    test_file.close();

    unsigned total = 0;
    unsigned passed = 0;

    for (unsigned test_idx = 0; test_idx < tests.size(); ++test_idx) {
        if (indices_to_run && !indices_to_run->count(test_idx)) {
            continue; // not selected
        }
        ++total;
        if (run_test(tests[test_idx], test_idx, verbose)) {
            ++passed;
        }
    }

    if (print_results) {
        std::cout << "Test " << (passed == total ? "succeeded" : "failed") << " for opcode file " << path << "\n";
        std::cout << "Results: " << passed << "/" << total << "\n";
    }
    return {passed, total};
}

int main(int argc, char** argv) {
    std::optional<std::string> test_file_arg = std::nullopt;
    std::optional<std::set<unsigned>> indices_to_run = std::nullopt;
    bool verbose = false;

    if (argc > 1) {
        test_file_arg = argv[1];
    }
    if (argc > 2) {
        indices_to_run = parse_test_indices(argv[2]);
        if (!indices_to_run) { return 1; }
    }
    if (argc > 3 && std::string_view(argv[3]) == "-v") {
        verbose = true;
    }

    std::vector<std::filesystem::path> files_to_run;
    bool print_results = true;
    if (test_file_arg) {
        files_to_run.push_back(*test_file_arg);
        print_results = true;
    } else {
        files_to_run = get_default_test_files();
        if (files_to_run.empty()) {
            std::cerr << "Error: No test files found.\n";
            return 1;
        }
    }

    unsigned total_passed = 0;
    unsigned total_tests = 0;
    unsigned files_passed = 0;
    unsigned total_files = 0;

    for (const auto& file : files_to_run) {
        auto [passed, total] = run_tests_in_file(file, indices_to_run, print_results, verbose);
        if (passed == total)
            files_passed++;
        total_files++;
        total_passed += passed;
        total_tests += total;
    }

    std::cout << "\nTests Passed: " << files_passed << "/" << total_files << "\n";
    std::cout << "\nOverall results: " << total_passed << "/" << total_tests << "\n";
    return (total_passed == total_tests) ? 0 : 1;
}
