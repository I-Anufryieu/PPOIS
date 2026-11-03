cmake_minimum_required(VERSION 3.10)
project(TheatreProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Указываем папку, где лежат все заголовочные файлы (.hpp)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Автоматически находим все .cpp файлы внутри папки src
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Создаем исполняемый файл проекта (назовем его theatre)
add_executable(theatre ${SOURCES})