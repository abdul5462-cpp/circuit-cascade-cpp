# Circuit Cascade ⚡

A terminal-based puzzle game built in **C++** using **Visual Studio**. Rotate and swap circuit tiles on a 2D grid to complete the power path before running out of moves.

## Features
- **Interactive Grid Gameplay:** Rotate tiles and swap adjacent pieces to connect power sources to endpoints.
- **Smart Hint System:** Evaluates valid moves to suggest circuit-completing or network-expanding plays.
- **Custom Console Styling:** Color-coded board elements using Windows Console API (`SetConsoleTextAttribute`).
- **Persistent High Scores:** Saves top player scores locally via C++ file handling.

## Controls
- `R <row> <col>` — Rotate the tile at `(row, col)`
- `S <row> <col> <U/D/L/R>` — Swap the tile at `(row, col)` Up, Down, Left, or Right
- `H` — Request a gameplay hint
- `Q` — Quit the current game

## How to Run
1. Open `Source2.cpp` in **Visual Studio** (Windows) or compile with `g++ Source2.cpp -o CircuitCascade.exe`.
2. Run the executable in Windows Command Prompt or PowerShell for full console color support.
