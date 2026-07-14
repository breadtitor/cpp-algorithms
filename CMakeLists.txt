cmake_minimum_required(VERSION 3.20)
project(cpp_algorithms VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(portfolio_algorithms INTERFACE)
target_include_directories(portfolio_algorithms INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
  target_compile_options(portfolio_algorithms INTERFACE /W4 /permissive-)
else()
  target_compile_options(portfolio_algorithms INTERFACE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_executable(algorithm_tests tests/test_main.cpp)
target_link_libraries(algorithm_tests PRIVATE portfolio_algorithms)
add_test(NAME algorithm_tests COMMAND algorithm_tests)
