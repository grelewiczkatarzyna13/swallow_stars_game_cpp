# Swallow Stars

**Swallow Stars** is a fast-paced, 2D arcade console game developed entirely in C++ as a final project for the *Basic Programming* university course. 

Instead of relying on external graphic engines, this game uses the native **Windows API** (`<windows.h>`) to render a dynamic, colorful world directly within the command prompt. The player controls a swallow trying to collect stars while avoiding increasingly difficult enemies and environmental hazards.

## Game Features
- **Dynamic Entities:** Collect falling stars to gain points while avoiding "Hunters" (enemies with their own movement and dashing mechanics).
- **Environmental Hazards & Helpers:** Watch out for the deadly fog that encroaches the board, and use the Albatross for a quick "taxi" escape.
- **Multiple Levels:** Game difficulty and parameters (time limits, spawn rates, swallow speed) are loaded dynamically from configuration files (`level1.txt`, `level2.txt`).
- **Local Leaderboard:** The game features a persistent ranking system that saves the top 5 highest scores to a `ranking.txt` file.

## Programming Concepts Demonstrated
This project highlights a solid understanding of fundamental and intermediate C++ mechanics:
- **Modular Architecture:** The codebase is cleanly separated into multiple `.cpp` and `.h` files (e.g., graphics handling, entities logic, ranking system).
- **Memory Management:** Use of dynamic memory allocation and deallocation (`malloc`, `free`) for rendering multiple entities like stars and hunters.
- **File I/O:** Reading game states from `.txt` config files and writing user scores to a ranking file.
- **Custom Game Loop:** Manual implementation of frame-based rendering, input handling (via `<conio.h>`), and collision detection (bounding box).

## Technologies
- **Language:** C++
- **Environment:** Windows Console (requires `<windows.h>`)

## How to compile and run

*Note: Because this game utilizes the Windows API for console coloring and cursor manipulation, it must be compiled and run on a Windows machine.*

1. Clone the repository and navigate to the folder.
2. Ensure you have the level configuration files (`level1.txt`, `level2.txt`) in the same directory as the source code.
3. Compile all `.cpp` files together using a C++ compiler (like MinGW/GCC):
   ```bash
   g++ *.cpp -o swallow_stars.exe