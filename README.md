# GRIDLOCK '02 — Windows Port

New York City, fall 2002. Skate through Hell’s Kitchen, take a cab through Midtown, or cross the bridge into New Jersey. There are twelve jobs to play through and a whole city to explore between them.

<p align="center">
  <a href="hells-kitchen.jpg"><img src="hells-kitchen.jpg" width="49%" alt="Skating toward a block party in Hell’s Kitchen"></a>
  <a href="midtown.jpg"><img src="midtown.jpg" width="49%" alt="Driving a yellow cab through Midtown at dusk"></a>
</p>

## Credits & Original Project

All credit for the game, engine, procedural world, vehicles, physics, graphics, sound effects, and music goes to the original author:

- **Original author:** **Bijan Bowen** ([Ominous Industries](https://github.com/OminousIndustries)) — *Claude Opus 5.6 test*
- **Original repository (macOS):** [OminousIndustries/gridlock-02](https://github.com/OminousIndustries/gridlock-02)

The entire game lives in [`gridlock.cpp`](gridlock.cpp) (~74,500 lines of C++17) and generates every street, building, vehicle, person, sign, sound effect, and song procedurally at startup with no external assets.

This fork adds **native Windows support** via [`win32_compat.h`](win32_compat.h) and minimal `#ifdef _WIN32` blocks in [`gridlock.cpp`](gridlock.cpp), keeping the original macOS build completely intact.

## Download & Play on Windows

1. Grab the latest **`gridlock.exe`** from the [Releases](https://github.com/Jfreu/gridlock-02-windows/releases) page.
2. Double-click `gridlock.exe` to play — it is a standalone portable binary with no external DLLs or assets required.

**Requirements:** Windows 10 / 11 (64-bit) and a GPU supporting **OpenGL 4.1 Core**.

## Build from Source on Windows

You’ll need MinGW-w64 (`g++`). If you don’t have it installed yet:

```powershell
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

Then run [`build_windows.bat`](build_windows.bat) or compile directly in PowerShell:

```powershell
g++ -std=c++17 -O2 -static-libgcc -static-libstdc++ "-Wl,--stack,16777216" gridlock.cpp -o gridlock.exe "-Wl,-Bstatic" -lwinpthread "-Wl,-Bdynamic" -lopengl32 -lgdi32 -lgdiplus -lwinmm -luser32 -lkernel32
.\gridlock.exe
```

## Build & Run on macOS

The original macOS build remains unchanged. You’ll need Apple’s Command Line Tools (`xcode-select --install`).

```sh
clang++ -std=c++17 -O2 gridlock.cpp -o gridlock \
  -framework Cocoa -framework OpenGL -framework CoreText \
  -framework CoreGraphics -framework AudioToolbox
./gridlock
```

## What Changed in the Windows Port

| Subsystem | Original (macOS) | Windows Port |
| --- | --- | --- |
| Window & Input | Cocoa (Objective-C runtime) | Win32 API + raw mouse input (`WM_INPUT`) |
| Graphics | `NSOpenGL` (OpenGL 4.1 Core) | WGL (`wglCreateContextAttribsARB`) + OpenGL 4.1 loader |
| 2D Signage & Text | CoreGraphics / CoreText | GDI+ (`win32_compat.h`) |
| Audio | AudioToolbox (`AudioUnit`) | WinMM (`waveOut`, stereo 44.1 kHz 16-bit PCM) |
| Keyboard Layout | `UCKeyTranslate` physical scan codes | `MapVirtualKeyA` (auto-detects **AZERTY** / **QWERTY**) |
| Fullscreen | `Cmd + F` | **`F11`** or **`Alt + Enter`** |
| Saves | `~/Library/Application Support/GRIDLOCK 02/save.txt` | `%APPDATA%\GRIDLOCK 02\save.txt` |
| Memory / Sleep | `mmap` / `munmap` / `usleep` | `VirtualAlloc` / `VirtualFree` / `Sleep` |

## Controls

Movement uses **physical key positions**, so **W A S D** on QWERTY maps automatically to **Z Q S D** on French AZERTY keyboards (and on-screen keycaps update accordingly).

| Key | Action |
| --- | --- |
| `W A S D` (`Z Q S D` AZERTY) or Arrows | Walk, drive, ride, steer |
| Mouse | Look around (click inside the window to capture) |
| `F` | Get in, steal, or exit a vehicle |
| `G` | Get on or off the skateboard |
| `Space` | Jump, ollie, hop, or handbrake |
| `Shift` | Sprint, manual, or wheelie |
| `J K L U I O N M` | Tricks on skateboard, BMX, and motorcycle |
| `J` or Left Click | Punch, swing, fire |
| `Q` or Right Click | Aim |
| `1 2 3 4` | Fists, bat, pistol, SMG |
| `X` | Crouch |
| `E` | Talk, buy, answer the phone, grab a bumper on the board |
| `Z` (physical `Z`, `W` on AZERTY) | Cinematic replay of the last trick, stunt, or crash |
| `H` | Horn / siren |
| `B` | Radio / music |
| `V` | Look back |
| `C` | Switch camera |
| `R` | Flip back on the wheels |
| `M` | Open the city map |
| `F11` or `Alt + Enter` | Toggle fullscreen (Windows) |
| `Tab` | Show all controls |
| `Esc` or `P` | Pause |

## Saved Progress

- **Windows:** `%APPDATA%\GRIDLOCK 02\save.txt`
- **macOS:** `~/Library/Application Support/GRIDLOCK 02/save.txt`
