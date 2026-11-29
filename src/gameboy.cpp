
#include "cpu.h"
#include <iostream>

int main(int argc, char** argv) {
    (void) argc;
    (void) argv;
    GenericMemory memory;
    Cpu cpu(memory);
    std::cout << "CPU State:" << std::endl << cpu << std::endl;
    return 0;
}
