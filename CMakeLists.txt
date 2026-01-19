cmake_minimum_required(VERSION 3.16)

project(TileRotationPuzzle LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib REQUIRED)

add_executable(TileRotationPuzzle
    src/main.cpp
    src/game.cpp
    src/grid.cpp
    src/tile.cpp
    src/levels.cpp
    src/ui.cpp
    src/audio.cpp
)

target_include_directories(TileRotationPuzzle PRIVATE src)
target_link_libraries(TileRotationPuzzle PRIVATE raylib)

# Platform-specific extras (raylib target usually handles these, but keep as safety)
if(APPLE)
  target_link_libraries(TileRotationPuzzle PRIVATE
    "-framework IOKit"
    "-framework Cocoa"
    "-framework OpenGL"
    "-framework CoreVideo"
  )
elseif(UNIX AND NOT APPLE)
  # Linux (often required depending on raylib build)
  target_link_libraries(TileRotationPuzzle PRIVATE m pthread dl)
elseif(WIN32)
  # Windows (often required depending on toolchain/raylib build)
  target_link_libraries(TileRotationPuzzle PRIVATE winmm gdi32)
endif()

add_custom_command(TARGET TileRotationPuzzle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:TileRotationPuzzle>/assets
)
