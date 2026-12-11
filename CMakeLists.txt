cmake_minimum_required(VERSION 3.15)

project(DataStructuresLibrary LANGUAGES CXX)

include(CTest)

add_library(data_structures INTERFACE)
add_library(data_structures::data_structures ALIAS data_structures)
target_include_directories(data_structures
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_compile_features(data_structures INTERFACE cxx_std_11)

add_executable(data_structures_app main.cpp)
target_link_libraries(data_structures_app PRIVATE data_structures)

if(BUILD_TESTING)
    add_executable(correctness_tests tests/unit_tests.cpp)
    target_link_libraries(correctness_tests PRIVATE data_structures)
    add_test(NAME correctness_tests COMMAND $<TARGET_FILE:correctness_tests>)

    add_test(
        NAME cli_int
        COMMAND $<TARGET_FILE:data_structures_app>
            int
            "${CMAKE_CURRENT_SOURCE_DIR}/sample_inputs/commands.txt"
            "${CMAKE_CURRENT_BINARY_DIR}/int-output.txt"
    )
    add_test(
        NAME cli_string
        COMMAND $<TARGET_FILE:data_structures_app>
            string
            "${CMAKE_CURRENT_SOURCE_DIR}/sample_inputs/commands_string.txt"
            "${CMAKE_CURRENT_BINARY_DIR}/string-output.txt"
    )
    add_test(
        NAME cli_double
        COMMAND $<TARGET_FILE:data_structures_app>
            double
            "${CMAKE_CURRENT_SOURCE_DIR}/sample_inputs/commands_double.txt"
            "${CMAKE_CURRENT_BINARY_DIR}/double-output.txt"
    )
endif()
