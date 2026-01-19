# Tile Rotation Puzzle

A 2D grid-based puzzle game developed with **Raylib (C++)** for the **SENG479 Game Programming** course.

---

## Gameplay
The player rotates **pipe tiles** on a grid to form a continuous connection from a **Start** tile to an **Exit (End)** tile.  
When a valid Start→End path exists through correctly connected pipe openings, the level is completed and the next level unlocks.

---

## Controls
| Input | Action |
|------|--------|
| Mouse Left | Select tile |
| R | Rotate selected tile (90°) |
| Enter / Space | Start game / Next level |
| Backspace | Reset level |
| H | Toggle hint |
| Esc | Return to main menu |

---

## Levels
- **Level 1:** 3×3 grid (tutorial)
- **Level 2:** 4×4 grid
- **Level 3:** 5×5 grid
- **Level 4:** 6×6 grid(locked tiles )
- **Level 5:** 7×7 grid (move limit challenge)

Difficulty increases with grid size and additional rule-based constraints.

## Special Level Rules

**Level 4 – Locked Tiles**  
Certain tiles are locked and cannot be selected or rotated.  
These tiles remain fixed throughout the level and force the player to plan around static constraints.

**Level 5 – Move Limit Challenge**  
The final level introduces a strict rotation limit.  
If the player exceeds the allowed number of moves, the level automatically resets, encouraging efficient and strategic gameplay.


---

##  Features
- Grid & Tile system (select / rotate / draw)
- Smooth 90° rotation animation
- Pipe tile types: Straight, Elbow, Tee, Cross, Start, End
- Start→End connectivity validation (BFS/DFS over the grid)
- Modular C++ architecture
- 60 FPS fixed game loop
---

## Architecture (Grid & Tile System)
- **tile.h / tile.cpp**: Defines pipe tile types and port logic (type + rotation), rotation animation helpers, and tile rendering.
- **grid.h / grid.cpp**: Manages the tile grid, mouse selection, rotation input, drawing, and Start→End connectivity check.
- **game.h / game.cpp**: Manages game states (Main Menu, Playing, Level Complete), level progression, and global rule enforcement such as move limits and level transitions.
- **puzzle.h / puzzle.cpp**: Implements win-condition validation by checking whether a valid Start→End path exists through connected pipe tiles.


---

## Build & Run Instructions

### macOS
```bash
brew install raylib cmake
cmake -S . -B build
cmake --build build
./build/TileRotationPuzzle
```

### Windows (MSYS2 MinGW64) 
```bash 
# In the MSYS2 MinGW64 terminal
pacman -S --needed mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-raylib

cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
./build/TileRotationPuzzle.exe
```

---

## Development Notes
This project was developed incrementally with frequent Git commits to reflect a clean and traceable development process.  
The codebase is modular and organized across multiple source files following course guidelines.