cmake_minimum_required(VERSION 3.28.3)

project(Logger VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

add_library(Result INTERFACE)
target_include_directories(Result INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(ResultExample exampels/ResultExample.cpp)
target_link_libraries(ResultExample PRIVATE Result)



include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(ResultTest tests/ResultTest.cpp)
target_link_libraries(ResultTest PRIVATE Result GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(ResultTest)
