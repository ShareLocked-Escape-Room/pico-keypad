# Host test of the keypad scan and its reports. It builds with the system compiler and needs no
# Pico SDK:
#   cmake -B build-tests -S tests && cmake --build build-tests
#   ctest --test-dir build-tests --output-on-failure

cmake_minimum_required(VERSION 3.13)

project(pico-keypad-tests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(test_typing test_typing.cpp)
target_compile_options(test_typing PRIVATE -Wall -Wextra -Werror)
target_include_directories(test_typing PRIVATE stubs ../src)

enable_testing()
add_test(NAME typing COMMAND test_typing)
