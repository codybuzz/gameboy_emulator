
#include "cpu.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

static void usage(const char* prog) {
    std::cerr << "usage: " << prog
              << " [--rom FILE] [--input FILE ADDR] [--output ADDR[:LEN]]\n"
              << "  ADDR/LEN accept decimal or 0x-prefixed hex\n";
}

// Copy a file's bytes into memory starting at addr. Returns false on error.
static bool load_file(Memory& memory, const std::string& path, Addr addr) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "error: cannot open " << path << "\n";
        return false;
    }
    std::vector<char> data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (addr + data.size() > memory.size()) {
        std::cerr << "error: " << path << " (" << data.size() << " bytes) does not fit at 0x"
                  << std::hex << addr << std::dec << "\n";
        return false;
    }
    for (std::size_t i = 0; i < data.size(); i++) {
        memory.write_byte(static_cast<Addr>(addr + i), static_cast<Byte>(data[i]));
    }
    return true;
}

static unsigned long parse_num(const std::string& s) {
    return std::stoul(s, nullptr, 0); // base 0: handles 0x prefix
}

int main(int argc, char** argv) {
    std::string rom_path;
    std::string input_path;
    Addr input_addr = 0;
    bool has_output = false;
    Addr output_addr = 0;
    unsigned long output_len = 1;

    try {
        for (int i = 1; i < argc; i++) {
            std::string arg = argv[i];
            if (arg == "--rom" && i + 1 < argc) {
                rom_path = argv[++i];
            } else if (arg == "--input" && i + 2 < argc) {
                input_path = argv[++i];
                input_addr = static_cast<Addr>(parse_num(argv[++i]));
            } else if (arg == "--output" && i + 1 < argc) {
                std::string spec = argv[++i];
                auto colon = spec.find(':');
                output_addr = static_cast<Addr>(parse_num(spec.substr(0, colon)));
                if (colon != std::string::npos) {
                    output_len = parse_num(spec.substr(colon + 1));
                }
                has_output = true;
            } else {
                usage(argv[0]);
                return 1;
            }
        }
    } catch (const std::exception&) {
        usage(argv[0]);
        return 1;
    }

    GenericMemory memory;
    Cpu cpu(memory);

    if (!rom_path.empty() && !load_file(memory, rom_path, 0x0000)) {
        return 1;
    }
    if (!input_path.empty() && !load_file(memory, input_path, input_addr)) {
        return 1;
    }

    // Run until the program executes HALT or STOP.
    if (!rom_path.empty()) {
        while (!cpu.is_halted()) {
            cpu.tick();
        }
    }

    std::cout << "Cpu State:" << std::endl << cpu.regs << std::endl;

    if (has_output) {
        std::printf("Memory at 0x%04X:", output_addr);
        for (unsigned long i = 0; i < output_len && output_addr + i < memory.size(); i++) {
            if (i % 16 == 0) {
                std::printf("\n%04lX:", output_addr + i);
            }
            std::printf(" %02X", memory.read_byte(static_cast<Addr>(output_addr + i)));
        }
        std::printf("\n");
    }
    return 0;
}
