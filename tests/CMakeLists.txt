
# Catch2
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

add_executable(catch_tests
    test_memory.cpp
    # ADD MORE CATCH2 TEST FILES HERE
)
target_link_libraries(catch_tests PRIVATE gameboy_lib Catch2::Catch2WithMain)
include(Catch)
catch_discover_tests(catch_tests)

set(COMPONENT_TESTS
    test_opcodes
    # ADD NON CATCH2 TEST FILES HERE
)
foreach(test_name IN LISTS COMPONENT_TESTS)
    add_executable(${test_name} ${test_name}.cpp)
    target_link_libraries(${test_name} PRIVATE gameboy_lib)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# TODO: clean this up later
find_package(nlohmann_json 3.11.3 REQUIRED)
target_link_libraries(test_opcodes PRIVATE nlohmann_json::nlohmann_json)
