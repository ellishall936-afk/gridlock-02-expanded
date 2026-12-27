@echo off
echo Building GRIDLOCK '02 for Windows, this takes a few minutes...
g++ -std=c++17 -O2 -static -Wl,--stack,16777216 gridlock.cpp -o gridlock.exe -lopengl32 -lgdi32 -lgdiplus -lwinmm -luser32 -lkernel32
if %errorlevel% neq 0 (
    echo Build failed!
    exit /b %errorlevel%
)
echo Done! Run gridlock.exe to play.
