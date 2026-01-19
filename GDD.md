# Game Design Document (GDD)
## Tile Rotation Puzzle

---

## 1. Game Overview

**Tile Rotation Puzzle** is a 2D grid-based puzzle game developed using Raylib (C++).
The player rotates **pipe tiles** to form a continuous connection from a **Start** tile to an **Exit (End)** tile.
The game focuses on logical thinking and path/connection building.


---

## 2. Genre
Puzzle

---

## 3. Target Platform
- Desktop (macOS, Windows)
- Keyboard + Mouse input

---

## 4. Core Gameplay Mechanics

### 4.1 Tile Selection
- Player selects a tile using the mouse.
- Selected tile is highlighted with a blue border.

### 4.2 Tile Rotation
- Pressing **R** rotates the selected tile by 90 degrees clockwise.
- Rotation includes a small animation for visual feedback.

### 4.3 Pipe Connectivity Check
- Each tile has open **ports** (Up/Right/Down/Left) depending on its type.
- Rotating a tile changes which ports face which direction.
- A connection is valid when two adjacent tiles have matching open ports facing each other.
- After each rotation, the grid performs a **Start→End connectivity test** (BFS/DFS).

### 4.4 Win Condition
- The level is completed when a valid connected path exists from **Start** to **End** through correctly connected ports.

### 4.5 Tile Types and Port Model
- Tile types: **Empty, Straight, Elbow, Tee, Cross, Start, End**
- Ports are represented as a 4-bit mask: **Up=1, Right=2, Down=4, Left=8**
- Rotation applies a 90° clockwise transformation to the port mask.


---

## 5. Game States
The game uses a state machine system:

- **Main Menu:** Start the game
- **Playing:** Active gameplay
- **Level Complete:** Level summary and progression

---

## 6. Level Design

### Level Progression
| Level | Grid Size | Difficulty | Special Rule |
|------|----------|------------|--------------|
| 1 | 3×3 | Easy (tutorial) | None |
| 2 | 4×4 | Medium | None |
| 3 | 5×5 | Hard | None |
| 4 | 6×6 | Hard+ | Locked tiles |
| 5 | 7×7 | Final | Move limit |

Difficulty increases with grid size and the introduction of rule-based constraints.

### Level-Specific Constraints

**Level 4 – Locked Tiles**  
Certain tiles are locked and cannot be selected or rotated.  
These tiles remain fixed throughout the level and force the player to plan the connection path around static constraints.

**Level 5 – Move Limit Challenge**  
The final level introduces a strict move limit based on the number of tile rotations.  
If the player exceeds the allowed number of moves, the level is automatically reset, encouraging efficient and strategic problem solving.



---

## 7. Controls

| Input | Action |
|------|--------|
| Mouse Left | Select tile |
| R | Rotate tile |
| Enter / Space | Start / Next level |
| Backspace | Reset level |
| H | Toggle hint |
| Esc | Return to menu |

---

## 8. Visual and Audio Style
- Minimalist 2D design
- Clean geometric shapes
- Subtle animations for tile rotation
- Color feedback for correct/incorrect tiles
- (Optional) Sound effects for rotation and level completion

---

## 9. Technical Implementation
- Language: C++
- Framework: Raylib
- Build system: CMake
- Architecture: Modular multi-file structure
- Frame rate: Fixed at 60 FPS
- Version control: GitHub with incremental commits

### 9.1 Grid & Tile Modules
- **tile.h / tile.cpp**: Defines pipe tile types and their port logic (Up/Right/Down/Left), rotation animation helpers, and tile rendering.
- **grid.h / grid.cpp**: Manages the grid layout, mouse selection, rotating tiles, drawing the grid, and validating Start→End connectivity (BFS/DFS).

### 9.2 Game and Puzzle Modules
- **game.h / game.cpp**: Manages game states (Main Menu, Playing, Level Complete), level loading, level progression, and enforcement of global rules such as move limits and level transitions.
- **puzzle.h / puzzle.cpp**: Implements win-condition validation by checking whether a valid Start→End path exists through the grid using connectivity traversal.



---

## 10. Progression and Goals
The player's goal is to solve all levels with the minimum number of moves.
Each level increases complexity and encourages more efficient problem-solving.

---
## 11. Design Challenges and Solutions

### Challenge
Efficiently validating whether the player has formed a valid Start→End path after each rotation.

### Solution
Each tile exposes a 4-bit **port mask** derived from its type and rotation.
After each move, the game runs a **BFS/DFS traversal** starting from the Start tile and follows valid port-to-port connections.
The level is solved if the traversal reaches the End tile.


---

## 12. Risks and Constraints
- Low technical risk (no physics, no AI, no collision detection)
- Deterministic gameplay logic
- High performance and stable FPS
- Simple input system reduces bugs

---

## 13. Future Improvements
- Additional levels
- Different tile themes (pipes, circuits, gears)
- Timer-based challenge mode
- Scoring system
- Sound and music polish
- Additional rule-based levels using the same constraint system (e.g., one-way tiles, fragile tiles)
