A raylib clone of space invaders in C using purely functional logic (minus the raylib code, but I can't do much about that)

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
