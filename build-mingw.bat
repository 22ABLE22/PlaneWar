@echo off
setlocal
cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERROR] g++ not found. Please install MinGW-w64 and add its bin folder to PATH.
    exit /b 1
)

if not exist "third_party\SDL2-2.30.3-mingw\include\SDL2\SDL.h" (
    echo [ERROR] SDL2 headers not found under third_party\SDL2-2.30.3-mingw.
    exit /b 1
)

if not exist "bin" mkdir "bin"

g++ -std=c++17 -O2 "src\PlaneWar.cpp" ^
    -I "third_party\SDL2-2.30.3-mingw\include\SDL2" ^
    -L "third_party\SDL2-2.30.3-mingw\lib" ^
    -static -lmingw32 -lSDL2main -l:libSDL2.dll.a ^
    -o "bin\PlaneWar.exe"

if errorlevel 1 (
    echo [ERROR] Build failed.
    exit /b 1
)

echo [OK] Built bin\PlaneWar.exe
exit /b 0
