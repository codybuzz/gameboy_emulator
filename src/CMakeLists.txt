set(TARGET gameboy)

add_library(${TARGET}_lib
    cpu.cpp
    memory.cpp
    registers.cpp
)

target_include_directories(${TARGET}_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${TARGET} gameboy.cpp)
target_link_libraries(${TARGET} PRIVATE ${TARGET}_lib)

# set a fallback log level
if(NOT DEFINED LOG_LEVEL)
    set(LOG_LEVEL 0)
endif()
target_compile_definitions(${TARGET} PRIVATE LOG_LEVEL=${LOG_LEVEL})

install(TARGETS ${TARGET} DESTINATION bin)
