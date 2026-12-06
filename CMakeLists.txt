cmake_minimum_required(VERSION 3.21)

project(chess-ml LANGUAGES CXX)

add_executable(chess-ml)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

target_compile_features(chess-ml PRIVATE cxx_std_20)

target_include_directories(chess-ml PRIVATE src)

set_target_properties(chess-ml PROPERTIES
    CXX_EXTENSIONS OFF
)

target_sources(chess-ml PRIVATE
    src/main.cpp
    src/chess/board.cpp
)
