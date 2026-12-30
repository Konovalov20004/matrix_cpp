cmake_minimum_required(VERSION 3.16)
project(matrix_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# Важно для Windows/MSVC, чтобы не конфликтовали runtime-библиотеки
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(matrix_tests
  tests/test_matrix.cpp
  raw_matrix.cpp
  vector_matrix.cpp
)

# Чтобы в тестах можно было писать #include "raw_matrix.h" без ../
target_include_directories(matrix_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(matrix_tests PRIVATE GTest::gtest_main)

if(MSVC)
  target_compile_options(matrix_tests PRIVATE /W4)
else()
  target_compile_options(matrix_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GoogleTest)
gtest_discover_tests(matrix_tests)