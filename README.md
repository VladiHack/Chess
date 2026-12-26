# Chess ♟️

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white) ![Visual Studio](https://img.shields.io/badge/Visual%20Studio-5C2D91?style=flat-square&logo=visualstudio&logoColor=white)

A console-based chess implementation in C++ demonstrating object-oriented programming, custom data structures and command-based game logic.

## Features

- Two sides and an 8 × 8 chessboard
- Piece-specific movement and pawn promotion
- Kingside and queenside castling
- Checkmate, stalemate, threefold repetition and insufficient-material checks
- Save and load games locally

## Getting started

The repository includes a Visual C++ project targeting Windows with the v143 toolset.

1. Clone the repository: `git clone https://github.com/VladiHack/Chess.git`
2. Open `Chess.vcxproj` in Visual Studio 2022 with the Desktop development with C++ workload.
3. Build and run the project.
4. Choose **New Game** or **Load Game** from the console menu.

## Game commands

| Input | Action |
| --- | --- |
| `e2 e4` | Move a piece from e2 to e4 |
| `0-0` | Kingside castling |
| `0-0-0` | Queenside castling |
| `save` | Save the current game |
| `exit` | Exit the game |

## Code organization

- `App`, `Game`, `Position` and `Board` — application flow and game state.
- `Piece` and its subclasses — different chess pieces.
- Command classes — moves, special moves and game-end checks.
- `MyString` and `MyVector` — custom data structures.


---

[More projects by Vladimir Boychev](https://github.com/VladiHack)
