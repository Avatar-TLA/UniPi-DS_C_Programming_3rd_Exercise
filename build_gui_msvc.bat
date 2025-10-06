@echo off
echo Building GUI version with MSVC...

if not exist obj mkdir obj

cl /W3 /c /Fo:obj/ src/gui_main.c
link obj/gui_main.obj /OUT:pizza_system_gui.exe user32.lib gdi32.lib /SUBSYSTEM:WINDOWS

echo Build complete! Run: pizza_system_gui.exe
pause
