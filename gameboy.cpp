
#include "cpu.h"
#include <iostream>

int main(int argc, char** argv) {
    Memory memory;
    Cpu cpu(memory);
    std::cout << "CPU State:" << std::endl << cpu << std::endl;
    return 0;
}
