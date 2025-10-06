@echo off
echo Cleaning build artifacts...

if exist build (
    echo Removing build/ directory...
    rmdir /s /q build
)

if exist obj (
    echo Removing obj/ directory...
    rmdir /s /q obj
)

if exist pizza_system.exe (
    echo Removing pizza_system.exe...
    del pizza_system.exe
)

if exist pizza_system_gui.exe (
    echo Removing pizza_system_gui.exe...
    del pizza_system_gui.exe
)

echo.
echo Clean complete!
echo.
pause