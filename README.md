A raylib clone of space invaders in C using purely functional logic (minus the raylib code, but I can't do much about that)

This was a learning experience writing C with using functional logic

## Why it's functional

The entire game runs as a pipeline of pure transformations on a single `GameState` struct. Each frame, `update_game` takes the current state by value and returns a new one — it never mutates the input. Sub-functions like `update_player`, `update_bullets`, `update_enemies`, and `update_collisions` follow the same pattern: in with old state, out with new state, no side effects. Input is collected into an `Events` struct first and then applied to produce the next state, keeping I/O cleanly separated from logic. Factory functions (`create_player`, `create_bullet`, `create_enemy`) and small helpers (`increment`, `decrement`, `update_enitity_x`) are pure functions with no hidden state. The main loop reduces to a single line: `game_state = update_game(game_state)`, making the data flow explicit and every frame reproducible from its inputs.

## Building

### Prerequisites

**macOS** — install Raylib via Homebrew:
```
brew install raylib
```

**Windows cross-compilation** — install mingw-w64:
```
brew install mingw-w64
```
Then install or build Raylib for the mingw target and set `RAYLIB_WIN` to its prefix (default: `/usr/local/opt/mingw-w64`).

**Linux cross-compilation** — easiest to run `make lin` natively on Linux. For macOS cross-compilation, point `RAYLIB_LIN` at a cross-compiled Raylib prefix.

### Build targets

| Command | Output | Platform |
|---|---|---|
| `make` / `make mac` | `build/main` | macOS |
| `make win` | `build/main.exe` | Windows (cross-compiled) |
| `make lin` | `build/main_linux` | Linux (cross-compiled) |
| `make debug` | `build/main` | macOS, unoptimised with debug symbols |
| `make run` | — | Build and run on macOS |
| `make clean` | — | Remove `build/` |
