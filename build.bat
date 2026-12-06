@echo off
gcc -std=c99 -Wall -Wextra -Iinclude src\main.c src\ui.c src\storage.c src\auth.c src\products.c src\suppliers.c src\transactions.c src\reports.c -o ims.exe
if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /b %ERRORLEVEL%
)
echo Build succeeded: ims.exe
