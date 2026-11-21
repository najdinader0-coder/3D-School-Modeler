cmake_minimum_required(VERSION 3.20)
project(SchoolCompiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# JSON library (downloaded automatically on the first configure).
include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)  # lets older CMake files build under CMake 4
FetchContent_Declare(json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(json)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(schoolc_core
  src/automaton.cpp
  src/lexer.cpp
  src/parser.cpp
  src/semantic.cpp
  src/json_output.cpp
  src/translator.cpp
  src/compiler.cpp
)
target_include_directories(schoolc_core PUBLIC include)
target_link_libraries(schoolc_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(schoolc src/cli_main.cpp)
target_link_libraries(schoolc PRIVATE schoolc_core)

enable_testing()
foreach(t automaton lexer parser semantic compile translator)
  add_executable(test_${t} tests/test_${t}.cpp)
  target_link_libraries(test_${t} PRIVATE schoolc_core)
  add_test(NAME ${t} COMMAND test_${t})
endforeach()