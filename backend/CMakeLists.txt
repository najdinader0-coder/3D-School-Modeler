cmake_minimum_required(VERSION 3.20)
project(SchoolCompiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Third-party libraries (downloaded automatically on the first configure).
include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)  # lets older CMake files build under CMake 4

FetchContent_Declare(json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)

# cpp-httplib: plain HTTP only, without optional OpenSSL / zlib / brotli.
set(HTTPLIB_USE_OPENSSL_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
set(HTTPLIB_USE_ZLIB_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
set(HTTPLIB_USE_BROTLI_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
FetchContent_Declare(httplib
  URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.18.3.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)

FetchContent_MakeAvailable(json httplib)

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
  src/api.cpp
)
target_include_directories(schoolc_core PUBLIC include)
target_link_libraries(schoolc_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(schoolc src/cli_main.cpp)
target_link_libraries(schoolc PRIVATE schoolc_core)

add_executable(schoolc_server src/server_main.cpp)
target_link_libraries(schoolc_server PRIVATE schoolc_core httplib::httplib)
if(WIN32)
  target_link_libraries(schoolc_server PRIVATE ws2_32)
  target_compile_definitions(schoolc_server PRIVATE _WIN32_WINNT=0x0A00)
endif()

enable_testing()
foreach(t automaton lexer parser semantic compile translator api)
  add_executable(test_${t} tests/test_${t}.cpp)
  target_link_libraries(test_${t} PRIVATE schoolc_core)
  add_test(NAME ${t} COMMAND test_${t})
endforeach()