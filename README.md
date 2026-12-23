# mp-word-game

C++ demo of placing words on a 15×15 board. It checks board bounds and letter collisions, supports horizontal and vertical plays, and can reject a play when the main word or a newly formed cross word is missing from a loaded word list.

This is a small placement exercise. A complete Scrabble game is unfinished.

## What it does

- Stores letters on a 15×15 grid.
- Places a word left-to-right or top-to-bottom.
- Rejects plays that leave the board or overwrite a different letter.
- Leaves the board unchanged when a play is rejected.
- Scores a successful play as the number of newly occupied cells.
- When a word list is loaded, requires every word of length 2 or more formed by the play (the main word and any perpendicular cross words) to appear in that list.

`words.txt` is a short sample list used by the built-in tests. A full dictionary is unfinished.

## Status

Working:

- Horizontal and vertical placement
- Bounds and collision checks
- Cross-word checks against a loaded word list
- Built-in tests in `main.cpp`

Unfinished:

- Full dictionary
- Letter values and board multipliers
- Tile rack, bag, and turn-based game loop
- Connectivity rules such as requiring later plays to touch existing tiles

## Build and run

Run these commands from the repository root so the tests can open `words.txt`:

```sh
g++ -Wall -Wextra -O2 -std=c++17 main.cpp -o demo
./demo
```

Expected output:

```text
Board tests passed
```

## Inspiration

The exercise is inspired by UAB MP coursework that used Board, Cell, Tile, and Dictionary modules. No original course archive code is included.
