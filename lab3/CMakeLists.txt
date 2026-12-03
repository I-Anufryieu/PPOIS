cmake_minimum_required(VERSION 3.16)
project(WeatherProject VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(INCLUDE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(INCLUDE_DIRS
    "${INCLUDE_ROOT}"
    "${INCLUDE_ROOT}/core"
    "${INCLUDE_ROOT}/measurements"
    "${INCLUDE_ROOT}/stations"
    "${INCLUDE_ROOT}/exceptions"
)

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_*.cpp")

add_executable(UnitTests
    ${TEST_SOURCES}
    ${CORE_SOURCES}
)
target_include_directories(UnitTests PRIVATE
    ${INCLUDE_DIRS}
    "${CMAKE_CURRENT_SOURCE_DIR}/tests"
)
target_compile_options(UnitTests PRIVATE --coverage -O0 -g -Wall -Wextra -Wpedantic)
target_link_options(UnitTests PRIVATE --coverage)

enable_testing()
add_test(NAME weather_tests COMMAND UnitTests)
