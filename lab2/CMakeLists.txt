cmake_minimum_required(VERSION 3.10)
project(TheatreProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(theatre ${SOURCES})

target_include_directories(theatre_app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Auditorium"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Employees"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Wardrobe"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/exceptions"
)