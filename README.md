# Tic Tac Toe

A console-based Tic Tac Toe mini game in C++ that demonstrates loops, arrays and conditional logic.

## Features

- Two modes: **two players** or **player vs computer**
- Board redraws after every move
- Win and draw detection (rows, columns, diagonals)
- Input validation (rejects invalid numbers and taken squares)
- Replay option with a running scoreboard
- Computer opponent: wins if it can, blocks your win, then prefers the centre, corners and sides

## Concepts Used

- 2D arrays (`char board[3][3]`)
- Loops and conditional statements
- Functions and modular design
- Input validation

## Project Structure

```
tic-tac-toe-game/
├── src/
│   └── main.cpp
├── .gitignore
├── LICENSE
├── Makefile
└── README.md
```

## Getting Started

### Prerequisites

A C++ compiler with C++11 support (e.g. `g++`).

### Build and Run

```bash
make
./ttt
```

Or compile directly:

```bash
g++ -std=c++11 -o ttt src/main.cpp
./ttt
```

On Windows, run `ttt.exe` instead of `./ttt`.

## How to Play

Squares are numbered 1 to 9:

```
     |     |
  1  |  2  |  3
     |     |
-----+-----+-----
     |     |
  4  |  5  |  6
     |     |
-----+-----+-----
     |     |
  7  |  8  |  9
     |     |
```

Enter the number of the square where you want to place your mark. X always goes first. Get three in a row to win.

## License

Released under the [MIT License](LICENSE).
