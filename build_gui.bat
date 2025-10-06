@echo off
echo Building GUI version...

if not exist build mkdir build
if not exist build\obj mkdir build\obj

REM Try gcc in PATH first, then try common MinGW location
gcc --version >nul 2>&1
if %errorlevel% equ 0 (
    set GCC=gcc
) else (
    if exist "C:\mingw64\bin\gcc.exe" (
        set GCC=C:\mingw64\bin\gcc
    ) else (
        echo GCC not found! Please install MinGW or add GCC to PATH.
        pause
        exit /b 1
    )
)

%GCC% -Wall -Wextra -std=c99 -c src/gui_main.c -o build/obj/gui_main.o
%GCC% build/obj/gui_main.o -o build/pizza_system_gui.exe -mwindows -luser32 -lgdi32

echo Build complete! Run: build/pizza_system_gui.exe
pause
