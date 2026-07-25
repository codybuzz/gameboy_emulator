cmake_minimum_required(VERSION 3.26)
project(gameboy_emulator)
set(TARGET gameboy)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# set a fallback log level
if(NOT DEFINED LOG_LEVEL)
    set(LOG_LEVEL 0)
endif()

add_executable(${TARGET} src/gameboy.cpp)

target_compile_definitions(${TARGET} PRIVATE LOG_LEVEL=${LOG_LEVEL})

target_sources(${TARGET} PRIVATE
    src/cpu.cpp
    src/memory.cpp
    src/registers.cpp
)
