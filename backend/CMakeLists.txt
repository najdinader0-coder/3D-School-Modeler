cmake_minimum_required(VERSION 3.20)
project(SchoolCompiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(schoolc_core
  src/automaton.cpp
  src/lexer.cpp
    src/parser.cpp
     src/semantic.cpp
)
target_include_directories(schoolc_core PUBLIC include)

enable_testing()

add_executable(test_automaton tests/test_automaton.cpp)
target_link_libraries(test_automaton PRIVATE schoolc_core)
add_test(NAME automaton COMMAND test_automaton)

add_executable(test_lexer tests/test_lexer.cpp)
target_link_libraries(test_lexer PRIVATE schoolc_core)
add_test(NAME lexer COMMAND test_lexer)
add_executable(test_parser tests/test_parser.cpp)
target_link_libraries(test_parser PRIVATE schoolc_core)
add_test(NAME parser COMMAND test_parser)
add_executable(test_semantic tests/test_semantic.cpp)
target_link_libraries(test_semantic PRIVATE schoolc_core)
add_test(NAME semantic COMMAND test_semantic)