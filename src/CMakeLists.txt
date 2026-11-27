set(TARGET gameboy)

add_library(${TARGET}_lib
    cpu.cpp
    cpu_instructions.cpp
    memory.cpp
    registers.hpp
)

target_include_directories(${TARGET}_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# set a fallback log level
if(NOT DEFINED LOG_LEVEL)
    set(LOG_LEVEL 0)
endif()
target_compile_definitions(${TARGET}_lib PUBLIC LOG_LEVEL=${LOG_LEVEL})

add_executable(${TARGET} gameboy.cpp)
target_link_libraries(${TARGET} PRIVATE ${TARGET}_lib)

install(TARGETS ${TARGET} DESTINATION bin)
