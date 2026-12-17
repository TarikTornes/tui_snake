# TUI Snake

A classic Snake game that runs in the terminal, written in C++17.

## Requirements

- A C++17 compiler (`c++`, `g++` or `clang++`)
- `make`
- A POSIX terminal (macOS or Linux)

## Build and run

```sh
make        # builds build/snake
make run    # builds and starts the game
make test   # builds and runs the unit tests
make clean  # removes the build output
```

The board size follows the size of your terminal. If the window is too
small, the game exits with a message; make it bigger and try again.

## Controls

| Key     | Action             |
|---------|--------------------|
| `w`     | Up                 |
| `a`     | Left               |
| `s`     | Down               |
| `d`     | Right              |
| `Enter` | Start / play again |
| `q`     | Quit               |

## Gameplay

| Symbol | Meaning                  |
|--------|--------------------------|
| `o`    | The snake                |
| `x`    | Apple (+1 point)         |
| `$`    | Golden apple (+5 points) |
| `#`    | Wall                     |

Eat apples to grow and score points. The game ends when the snake hits a
wall or bites itself.

## Project structure

```
.
├── include/    headers (.hpp)
├── src/        sources (.cpp)
├── tests/      unit tests
├── build/      build output (not tracked)
├── Makefile
└── README.md
```

Each module has a header in `include/` and, if needed, a source in `src/`:

| File                  | Role                                             |
|-----------------------|--------------------------------------------------|
| `main.cpp`            | Entry point and main game loop                   |
| `game.hpp/.cpp`       | Game state, apple spawning, collisions, score    |
| `entity.hpp/.cpp`     | `Entity` base class, `Wall`, `Apple`, `GoldenApple` |
| `snake.hpp/.cpp`      | The snake (movement, growth, self-collision)     |
| `grid.hpp`            | Generic 2D grid template                         |
| `renderer.hpp/.cpp`   | Draws the board and the start/game-over screens  |
| `terminal.hpp/.cpp`   | Raw terminal mode and non-blocking key input     |
| `types.hpp/.cpp`      | `Pos`, `Direction` and game constants            |
| `exceptions.hpp`      | Game exception hierarchy                         |
| `helper.hpp/.cpp`     | Small utilities                                  |
| `tests/`              | Unit tests                                       |

## License

MIT, see [LICENSE](LICENSE).
