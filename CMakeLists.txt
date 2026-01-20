cmake_minimum_required(VERSION 3.15)
project(PuzzlePipes)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib 5.0 REQUIRED)

add_executable(PuzzlePipes
    main.cpp
    game.cpp
    grid.cpp
    tile.cpp
    flow.cpp
    levels.cpp
    assets.cpp
    audio.cpp
)

target_link_libraries(PuzzlePipes raylib)
