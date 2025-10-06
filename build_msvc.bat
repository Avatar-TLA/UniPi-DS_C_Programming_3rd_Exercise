@echo off
echo Building console version with MSVC...

if not exist obj mkdir obj

cl /W3 /c /Fo:obj/ src/main.c src/utils.c src/startup.c src/admin.c src/notifications.c src/orders.c src/client.c src/client_operations.c src/order_system.c
link obj/*.obj /OUT:pizza_system.exe

echo Build complete! Run: pizza_system.exe
pause