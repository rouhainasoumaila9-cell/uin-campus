cmake_minimum_required(VERSION 3.20)

project(TP7_CarteCampus LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(tp7
    main.cpp
    carte_campus.cpp
)

target_compile_options(tp7 PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
)
