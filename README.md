# GRIDLOCK '02 – Expanded

An expanded version of GRIDLOCK '02, the open-world New York game set in 2002. It runs on Windows and is still a single C++ file with no outside art or sound files.

![Times Square before and after](pictures/4-times-square.jpg)

## Play it

1. Download the zip from this page's **Releases**.
2. Unzip it. Keep `gridlock.exe` and `libwinpthread-1.dll` in the same folder.
3. Run `gridlock.exe`.

You need 64-bit Windows 10 or 11 and a graphics card with OpenGL 4.1. Windows may show a warning because the game isn't signed. You can read the source and build it yourself instead.

## What was added

- **Missions:** 32 instead of 12, with a page in the pause menu to start any of them
- **Air:** planes, helicopters, carrier jets, a supersonic airliner and a parachute
- **Water:** boats, speedboats, and an ocean liner and aircraft carrier you can walk around and sail
- **Subway:** 4 lines and 16 stations with trains to ride
- **Interiors:** shops and lobbies, three skyscrapers with every floor, the Grand Terminal, the Public Library and The Garden
- **More to drive:** bicycles, quarry diggers, parked cars, ambulance and fire shifts
- **Police:** a star system
- **Weapons and physics:** six new weapons, breakable surroundings, soft-body motorbike damage and new ragdolls
- **City life:** a home and garage, clothes and board shops, and ten businesses to buy
- **Time and weather:** day and night, changing weather and a winter season
- **Graphics:** new clouds, reflections, shadows, sunbeams and grass
- **Extras:** photo mode, controller support and mouse sensitivity

## Controls

Press `Tab` in the game for the full list, which changes with what you're doing.

| Key | Action |
| --- | --- |
| `W A S D`, mouse | Move, look |
| `F` | Get in or out of a vehicle |
| `G` | Skateboard on or off |
| `E` | Talk, buy, go inside |
| `Space`, `Shift` | Jump, sprint |
| `1` to `0`, wheel | Weapons |
| `R` | Put a stuck vehicle back on a road |
| `M`, `Esc` | Map, pause and options |
| `F11` | Full screen |

## Build it

Install MinGW-w64 (`winget install BrechtSanders.WinLibs.POSIX.UCRT`), then run `build_windows.bat`.

## Contribute

1. Fork this repository.
2. Change `gridlock.cpp`, build it and play the part you changed.
3. Open a pull request saying what you changed and how you tested it.

Found a bug? Open an issue. If the game crashed, include the entry from `%APPDATA%\GRIDLOCK 02\problems.txt`.

## Known limits

- Only tested on Windows, on one PC. The Mac code is still in the file, but this version hasn't been built on a Mac.
- Controller support has only been tested with simulated input.

## Credits and licence

- **Original game:** Bijan Bowen, [OminousIndustries/gridlock-02](https://github.com/OminousIndustries/gridlock-02), released into the public domain
- **Windows port:** Jfreu, [gridlock-02-windows](https://github.com/Jfreu/gridlock-02-windows), including `win32_compat.h`
- **This version:** ideas and playtesting by the repository owner, code written with Claude Opus 5.6

The additions in this version are public domain too (see `LICENSE`). The Windows port had no licence file of its own when this was made, so `LICENSE` doesn't speak for Jfreu's work.
