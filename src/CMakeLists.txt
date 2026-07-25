set(TARGET gameboy)

# set a fallback log level
if(NOT DEFINED LOG_LEVEL)
    set(LOG_LEVEL 0)
endif()

add_executable(${TARGET} gameboy.cpp)

target_compile_definitions(${TARGET} PRIVATE LOG_LEVEL=${LOG_LEVEL})

target_sources(${TARGET} PRIVATE
    cpu.cpp
    memory.cpp
    registers.cpp
)

install(TARGETS ${TARGET} DESTINATION bin)
