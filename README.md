# Connect 4: Power-Up Edition

An advanced connect four strategy game developed in C programming language that is more complex than the conventional version of connect four in terms of features and customization options.

---

## Table of Contents

- [Overview](#overview)
- [Key Components](#key-components)
- [Technical Architecture](#technical-architecture)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Compilation](#compilation)
  - [Download Pre-compiled Binaries](#download-pre-compiled-binaries)

---

## Overview

The regular Connect 4 game has certain restrictions, such as being confined to 6x7 squares, using two players only from one place, and having no record keeping features. The game **Connect 4: Power-Up Edition** overcomes these problems by providing a menu-based modular C program that allows variable board size and incorporates power-ups for players.

---

## Key Components

### Game Modes
- **Player vs. Player (PvP):** Two-player local mode with customizable names. The players use `X` and `O`.
- **Player vs. Computer (PvC):** Single-player mode with three AI difficulty levels:
  - **Easy:** Randomly selects a legal move.
  - **Normal:** Uses the negamax search with a 100 ms search budget.
  - **Hard:** Uses the same search with a 1000 ms search budget.

### Customization & Rules
- **Custom Grid Settings:** Choose a board from 4x4 to 20x20 and, on custom boards, a winning sequence of 4 or 5 discs. The board uses fixed-size arrays.
- **Power-Ups:** Unique discs to use once per game:
  - **Bomb Disc:** Removes surrounding discs when placed.
  - **Anvil Disc:** Removes an entire column when placed.
- **Undo Feature:** Undo last move during gameplay session.

### Saving & Progression
- **Scoring & Best Streaks:** Points scored depend on board size, effectiveness of moves and difficulty of AI. Saves both best and all time win streaks.
- **Saving & Loading Games:** Save unfinished games to one of five slots and resume them later. Saves include move history so the game can be validated and undo can continue after loading.
- **Input closed during a game:** The current game is saved automatically before exit when possible.
- **Leaderboard & History:** Save statistics on persistent storage including total wins, losses, scores, and best streaks.

---

## Technical Architecture

The program employs the standard C libraries such as stdio.h, string.h, time.h, and stdlib.h and exhibits several concepts of system programming:

| Concept | Implementation |
| :--- | :--- |
| **Fixed-size board storage** | Stores boards up to 20x20 in `GameState`; dimensions are selected per game. |
| **Recursive search** | Negamax recursively searches legal moves with alpha-beta pruning and iterative deepening. |
| **Structures and pointers** | Separates canonical game state, game configuration, and move history. |
| **File handling** | Stores save slots and leaderboard statistics in checksummed binary files. |
| **Input Validations** | Validates menu input and column input to avoid out-of-bound actions. |

---

## Getting Started

### Prerequisites

- **Operating System:** Windows, Linux, or macOS
- **Compiler:** GCC (MinGW on Windows, GCC on Linux, or Clang / Xcode Command Line Tools on macOS)
- **IDE (Optional):** Visual Studio Code or Dev-C++

### Build and test

First, clone the repository and navigate into the project folder:

```bash
git clone [https://github.com/Asher-1971/Connect4](https://github.com/Asher-1971/Connect4)
cd Connect4
```

The project is organized into `include/`, `src/`, and `tests/`. Power-ups
are selected at runtime in the new-game menu; they are not controlled by a
compile-time macro.

#### Windows (PowerShell)

Build and run:

```powershell
gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude src\game.c src\stats.c src\module3.c src\saveload.c src\rules.c src\terminal.c -o connect4.exe
.\connect4.exe
```

Build and run all test programs:

```powershell
gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_canonical_state.c src\module3.c src\rules.c src\terminal.c -o test-rules.exe
.\test-rules.exe

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_saveload.c src\saveload.c src\rules.c src\terminal.c -o test-saveload.exe
.\test-saveload.exe

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_stats.c src\stats.c src\saveload.c src\rules.c -o test-stats.exe
.\test-stats.exe

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_terminal_input.c src\terminal.c src\rules.c -o test-terminal-input.exe
.\test-terminal-input.exe
```

#### Linux and macOS

Use forward slashes and omit `.exe`:

```bash
gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude src/game.c src/stats.c src/module3.c src/saveload.c src/rules.c src/terminal.c -o connect4
./connect4

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests/test_canonical_state.c src/module3.c src/rules.c src/terminal.c -o test-rules
./test-rules

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests/test_saveload.c src/saveload.c src/rules.c src/terminal.c -o test-saveload
./test-saveload

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests/test_stats.c src/stats.c src/saveload.c src/rules.c -o test-stats
./test-stats

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests/test_terminal_input.c src/terminal.c src/rules.c -o test-terminal-input
./test-terminal-input
```

Clang users can substitute `clang` for `gcc`. From a Linux/macOS shell, use
forward slashes in paths; backslashes are not path separators in Bash.

### Download Pre-compiled Binaries

In case you do not want to compile the source code yourself, pre-compiled binaries are available for Windows, Linux, and macOS in the [Releases](https://github.com/Asher-1971/Connect4/releases) section.

| Operating System | File | Instructions |
| :--- | :--- | :--- |
| **Windows** | `connect4-windows-x64.exe` | Just download and double-click to execute, or execute from Command Prompt. |
| **Linux** | `connect4-linux-x64` | Run `chmod +x connect4-linux-x64 && ./connect4-linux-x64`. |
| **macOS** | `connect4-macos-universal` | Run `chmod +x connect4-macos-universal && ./connect4-macos-universal`. |
