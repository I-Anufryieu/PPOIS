cmake_minimum_required(VERSION 3.16)
project(WeatherProject VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(INCLUDE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/include")
file(GLOB INCLUDE_ENTRIES LIST_DIRECTORIES true "${INCLUDE_ROOT}/*")
set(INCLUDE_DIRS "${INCLUDE_ROOT}")
foreach(entry IN LISTS INCLUDE_ENTRIES)
    if(IS_DIRECTORY "${entry}")
        list(APPEND INCLUDE_DIRS "${entry}")
    endif()
endforeach()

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

file(GLOB APP_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/app/*.cpp")
if(APP_SOURCES)
    add_executable(weather_cli
        ${APP_SOURCES}
        ${CORE_SOURCES}
    )
    target_include_directories(weather_cli PRIVATE ${INCLUDE_DIRS})
    target_compile_options(weather_cli PRIVATE -O0 -g -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME weather_tests COMMAND UnitTests)
