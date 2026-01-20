# Pipe Rotation Puzzle

## Course Information
- **Course:** SENG479 – Game Programming
- **Term:** 2025–2026 Fall
- **Project Type:** Final Project

---

## Group Members
- Gül Deniz Özdemir  
- Ezgi Sıla Çağlar  
- Ayşe Berfin Özçelik  
- Aslı Ceren Can  
- Melike Şahin  
- Ezginur Kalfaoğlu  

---

## Game Description
Pipe Rotation Puzzle is a puzzle game where the player rotates pipe tiles to create a correct path from the starting point to the destination. The objective is to rotate the pipes correctly and form a continuous path so that the character can move step by step and reach the end point.

---

## Gameplay Features

### Core Mechanics
- Rotate pipe tiles (90° per action)
- Create a continuous valid path
- Automatic path validation
- Character moves along the path
- Level completion when the destination is reached

### Controls
- **Mouse:** Select and rotate tiles
- **Keyboard:** Menu navigation and basic actions

### Level System
- 10 levels in total
- Difficulty increases progressively:
  - Larger grids
  - More misleading pipes
  - More complex layouts

### Audio & Visual Feedback
- Sound effects for tile rotation
- Level completion sound
- Visual highlighting for interaction feedback
- UI transitions between menus and levels

---

## Win Condition
- A level is completed when the character reaches the destination tile using a valid continuous path.

---

## Installation & Run Instructions

### Requirements
- CMake 3.16+
- C++17 compatible compiler
- raylib 5.0+
- Git
- Windows: Visual Studio 2022
- macOS: Xcode command line tools

---

### macOS Build & Run
```bash
mkdir build
cd build
cmake ..
cmake --build .
./PuzzlePipes
 
 
### Windows Build & Run (MinGW)
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
PuzzlePipes.exe

### Windows Visual Studio Solution
A Visual Studio solution (.sln) is provided in the repository as required by the course instructions.
The project can be opened and built directly using Visual Studio 2022.


### Technologies Used
	•	C++
	•	raylib
	•	CMake
	•	Git / GitHub

### Asset Credits
	•	UI icons: Sprout Lands Asset Pack
https://cupnooble.itch.io/sprout-lands-asset-pack
	•	Sound effects: FreeSound.org (village game search results)
https://freesound.org/search/?q=village+game
	•	Pipe tiles & custom graphics: Created by the team
	•	Fonts: Google Fonts – Roboto oldu mu
