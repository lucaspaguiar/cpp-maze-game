# a-Maze'n Game

A small top-down dungeon crawler written in C++ with [SFML 3](https://www.sfml-dev.org/). Find keys to open doors, drink potions to heal, avoid the traps, the spiders and the bats, and take the stairs down to the next level. The game gets 10% harder each time you clear a level. When you die, you go back to the first level.

![Level 1](docs/screenshot.png)

## Download

Ready-to-play builds for Windows, macOS and Linux are on the [Releases page](https://github.com/lucaspaguiar/cpp-maze-game/releases/latest). The release notes explain how to open each one.

## Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D` / arrow keys | Move |
| `V` | Show the enemies' lines of sight (debug) |
| `R` | Skip to the next level (debug) |
| `Esc` | Quit |

## Building

You need [CMake](https://cmake.org/download/) 3.28 or newer, Git, and a C++17 compiler. CMake downloads SFML and tinyxml2 for you during the first configure, so nothing else needs to be installed.

### Windows

Install [Visual Studio 2022](https://visualstudio.microsoft.com/) (or the Build Tools) with the **Desktop development with C++** workload. Then, in a Developer PowerShell:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\bin\MazeGame.exe
```

You can also open the folder in Visual Studio ("Open a local folder") and it will pick up `CMakeLists.txt`.

### macOS

Install the Xcode command line tools and CMake (for example `xcode-select --install` and `brew install cmake`), then:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
open build/bin/MazeGame.app
```

### Linux

On Debian/Ubuntu, install the X11 and OpenGL headers first:

```bash
sudo apt install build-essential cmake git libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
  libgl1-mesa-dev libegl1-mesa-dev
```

Then build and run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/bin/MazeGame
```

The game data is copied to `build/bin/assets` next to the executable (on macOS, into `build/bin/MazeGame.app`), so you can start the game from any folder.

To make a download package (`.zip` on Windows, `.dmg` on macOS, `.tar.gz` on Linux), run `cpack -C Release` inside `build/`.

## Releasing

1. Open a PR that bumps `VERSION` in the `project()` line of `CMakeLists.txt` (e.g. `1.0.0` → `1.1.0`).
2. Merge it.

CI builds every platform, then creates the `v1.1.0` tag and a GitHub release with the packages attached. Pushes to `master` whose version is already released just build. Pushing a `vX.Y.Z` tag by hand also works, as long as it matches `VERSION`.

## Making levels

Levels are made with the [Tiled](https://www.mapeditor.org/) map editor and live in `assets/`. Each tile layer is read by its name:

| Layer | What it creates |
|---|---|
| `Background` | Floor, drawn under everything else |
| `Wall` | Solid wall; also blocks enemy sight |
| `Door` | Locked door; walk into it with a key to open it |
| `Key`, `Potion`, `Trap` | Pick-ups and hazards |
| `Stair` | Exit to the next level |
| `PlayerSpawnPoint`, `SpiderSpawnPoints`, `BatSpawnPoints` | Where the player and enemies start (any tile) |

Save tile layers as **CSV** (Tiled's default) or XML, then add the file name to the `LEVELS` list in `src/MazeMain.cpp`.

## Project layout

```
assets/   levels (.tmx), sprite sheet and font
src/      game code
```

## Credits

- Font: [Press Start 2P](https://fonts.google.com/specimen/Press+Start+2P) by CodeMan38, SIL Open Font License 1.1 (`assets/fonts/OFL.txt`).
- Libraries: [SFML](https://github.com/SFML/SFML) (zlib licence) and [tinyxml2](https://github.com/leethomason/tinyxml2) (zlib licence).
