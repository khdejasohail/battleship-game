# Battleship — Console Game (C++)

A console-based two-player Battleship game built in C++, where Player 1 places ships on a grid and Player 2 attacks to sink them.

## Overview

Classic Battleship gameplay implemented entirely in the terminal. The grid size is customizable (5x5 to 10x10), ship count scales with grid size, and the game includes a lives system that adds a survival twist — missed attacks cost lives.

## Features

- Customizable grid size (5–10)
- Ship placement with validation (no overlaps, no out-of-bounds)
- Horizontal and vertical ship orientation
- Turn-based attack system with hit/miss tracking
- Lives system — losing all lives ends the game even if ships remain
- Accuracy percentage calculated at the end of the game
- ASCII art intro screen

## Tech Stack

- **C++**
- Core concepts used: 2D arrays, loops, functions, conditionals, input validation

## How to Run

1. Compile the code:
   ```bash
   g++ battleship.cpp -o battleship
   ```
2. Run it:
   ```bash
   ./battleship
   ```
3. Follow on-screen prompts to place ships (Player 1) and attack (Player 2).

## Team

Group project developed as part of coursework at NUST.
