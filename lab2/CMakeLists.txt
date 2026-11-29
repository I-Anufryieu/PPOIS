cmake_minimum_required(VERSION 3.16)
project(TheatreProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(INCLUDE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(INCLUDE_DIRS
    "${INCLUDE_ROOT}"
    "${INCLUDE_ROOT}/Auditorium"
    "${INCLUDE_ROOT}/Ticketing"
    "${INCLUDE_ROOT}/Finance"
    "${INCLUDE_ROOT}/Subscriptions"
    "${INCLUDE_ROOT}/Repertoire"
    "${INCLUDE_ROOT}/Casting"
    "${INCLUDE_ROOT}/Schedule"
    "${INCLUDE_ROOT}/Employees"
    "${INCLUDE_ROOT}/Wardrobe"
    "${INCLUDE_ROOT}/Core"
    "${INCLUDE_ROOT}/exceptions"
)

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(lab2_cli
    app/main.cpp
    ${CORE_SOURCES}
)
target_include_directories(lab2_cli PRIVATE ${INCLUDE_DIRS})

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_*.cpp")

add_executable(UnitTests
    ${TEST_SOURCES}
    ${CORE_SOURCES}
)
target_include_directories(UnitTests PRIVATE
    ${INCLUDE_DIRS}
    "${CMAKE_CURRENT_SOURCE_DIR}/tests"
)
target_compile_options(UnitTests PRIVATE --coverage -O0 -g)
target_link_options(UnitTests PRIVATE --coverage)

enable_testing()
add_test(NAME lab2_tests COMMAND UnitTests)
