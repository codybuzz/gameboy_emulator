
#include "cpu.h"
#include "logger.h"
#include <iostream>

int main(int argc, char** argv) {
    Memory memory;
    Cpu cpu(memory);
    std::cout << "CPU State:" << std::endl << cpu << std::endl;
    LOG_ERROR("MAIN", "ERROR");
    LOG_WARNING("MAIN", "WARNING");
    LOG_INFO("MAIN", "INFO");
    LOG_DEBUG("MAIN", "DEBUG");
    return 0;
}
