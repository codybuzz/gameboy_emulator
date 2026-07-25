set(COMPONENT_TESTS
    test_opcodes
)

foreach(test_name IN LISTS COMPONENT_TESTS)
    add_executable(${test_name} ${test_name}.cpp)
    target_link_libraries(${test_name} PRIVATE gameboy_lib)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
