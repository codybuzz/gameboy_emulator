cmake_minimum_required(VERSION 3.26)
project(gameboy_emulator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")

enable_testing()

add_subdirectory(src)
add_subdirectory(tests)
