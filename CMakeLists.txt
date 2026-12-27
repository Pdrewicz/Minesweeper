cmake_minimum_required(VERSION 4.4)
project(Minesweeper)

set(CMAKE_CXX_STANDARD 20)

add_executable(Minesweeper main.cpp
        Game/Map.cpp
        Game/Map.h
        Game/Renderer.cpp
        Game/Renderer.h
        Game/Input.cpp
        Game/Input.h
        Shared/rlutil.h
        Shared/ColorManager.cpp
        Shared/ColorManager.h
        Menu/Menu.cpp
        Menu/Menu.h
        Menu/MainMenu.cpp
        Menu/MainMenu.h
        Menu/SettingsMenu.cpp
        Menu/SettingsMenu.h
)
