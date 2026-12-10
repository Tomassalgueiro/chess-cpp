cmake_minimum_required(VERSION 3.21)

project(chess-cpp LANGUAGES CXX)

add_executable(chess-cpp)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

target_compile_features(chess-cpp PRIVATE cxx_std_20)

target_include_directories(chess-cpp PRIVATE src)

set_target_properties(chess-cpp PROPERTIES
    CXX_EXTENSIONS OFF
)

target_sources(chess-cpp PRIVATE
    src/main.cpp
    src/chess/board.cpp
)
