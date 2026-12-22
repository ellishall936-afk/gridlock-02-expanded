@echo off
echo Building standalone GRIDLOCK '02 for Windows...
g++ -std=c++17 -O2 -static-libgcc -static-libstdc++ -Wl,--stack,16777216 gridlock.cpp -o gridlock.exe -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic -lopengl32 -lgdi32 -lgdiplus -lwinmm -luser32 -lkernel32
if %errorlevel% neq 0 (
    echo Build failed!
    exit /b %errorlevel%
)
echo Done! Run gridlock.exe to play.
