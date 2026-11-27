cmake_minimum_required(VERSION 4.4)
project(Minesweeper)

set(CMAKE_CXX_STANDARD 20)

add_executable(Minesweeper main.cpp
        Map.cpp
        Map.h
        Renderer.cpp
        Renderer.h
        Input.cpp
        Input.h
        rlutil.h
)
