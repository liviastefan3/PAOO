cmake_minimum_required(VERSION 3.10)
project(Lab7 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_executable(lab7
    src/main.cpp
    src/Punct.cpp
    src/Util.cpp
    src/Figura.cpp
    src/Cerc.cpp
    src/Dreptunghi.cpp
    src/Triunghi.cpp
    src/Desen.cpp
)

target_include_directories(lab7 PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_compile_options(lab7 PRIVATE -Wall -Wextra -Wpedantic)