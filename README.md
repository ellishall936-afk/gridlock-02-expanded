# GRIDLOCK '02

New York City, fall 2002. Skate through Hell’s Kitchen, take a cab through Midtown, or cross the bridge into New Jersey. There are twelve jobs to play through and a whole city to explore between them.

<p align="center">
  <a href="hells-kitchen.jpg"><img src="hells-kitchen.jpg" width="49%" alt="Skating toward a block party in Hell’s Kitchen"></a>
  <a href="midtown.jpg"><img src="midtown.jpg" width="49%" alt="Driving a yellow cab through Midtown at dusk"></a>
</p>

This is the game from Bijan Bowen’s Claude Opus 5.6 test. The entire game lives in [`gridlock.cpp`](gridlock.cpp). It generates the streets, vehicles, people, sound effects and music at startup.

This fork adds a native **Windows port** (`win32_compat.h` + `#ifdef _WIN32` blocks in `gridlock.cpp`, preserving macOS compatibility) using Win32, WGL OpenGL 4.1 Core, GDI+, and WinMM — no external libraries required beyond MinGW-w64 (`g++`).

## Run it on Windows

You’ll need MinGW-w64 (`g++`). Either run `build_windows.bat` or execute in PowerShell/CMD:

```sh
g++ -std=c++17 -O2 -Wl,--stack,16777216 gridlock.cpp -o gridlock.exe \
  -lopengl32 -lgdi32 -lgdiplus -lwinmm -luser32 -lkernel32
.\gridlock.exe
```

- Press **F11** or **Alt+Enter** to toggle fullscreen.
- Movement uses physical key positions (supports **AZERTY** and **QWERTY** layouts automatically).
- Progress is saved in `%APPDATA%\GRIDLOCK 02\save.txt`.

## Run it on macOS

You’ll need Apple’s Command Line Tools. If you don’t have them, run `xcode-select --install` in Terminal first.

Choose **Code → Download ZIP**, unzip the folder, then open Terminal in the folder containing `gridlock.cpp` and run

```sh
clang++ -std=c++17 -O2 gridlock.cpp -o gridlock \
  -framework Cocoa -framework OpenGL -framework CoreText \
  -framework CoreGraphics -framework AudioToolbox
./gridlock
```

The game uses macOS frameworks and needs no extra assets or libraries.

## First ride

Press **G** to grab your skateboard, **W** to push and **Space** to ollie. Land a trick or wreck a car, then hit **Z** to watch the replay.

| Key | Action |
| --- | --- |
| WASD or arrow keys | Move or steer |
| Mouse | Look around |
| F | Get in or out of a vehicle |
| G | Get on or off the skateboard |
| Space | Jump, ollie, hop or use the handbrake |
| Shift | Sprint, manual or wheelie |
| E | Talk, buy something or answer the phone |
| M | Open the city map |
| Z | Replay the last trick, stunt or crash |
| Tab | Show all controls |
| Esc | Pause |

Progress is saved in `~/Library/Application Support/GRIDLOCK 02/save.txt`.
