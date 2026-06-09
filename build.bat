@echo off
title Build 2D Graphics Editor
echo ==========================================================
echo           2D Graphics Editor C Build System
echo ==========================================================
echo.

:: 1. Search for gcc in PATH
where gcc >nul 2>nul
if %ERRORLEVEL% equ 0 (
    echo [+] Found GCC in PATH. Compiling...
    gcc -Wall -Wextra -std=c99 -o editor.exe main.c graphics.c editor.c
    if %ERRORLEVEL% equ 0 (
        echo.
        echo [SUCCESS] Compilation successful!
        echo           Run 'editor.exe' to start the application.
    ) else (
        echo.
        echo [ERROR] Compilation failed.
    )
    goto end
)

:: 2. Search for MSYS2 GCC path typically installed on Windows C:\msys64
if exist C:\msys64\mingw64\bin\gcc.exe (
    echo [+] Found MSYS2 MinGW64 GCC. Compiling...
    C:\msys64\mingw64\bin\gcc.exe -Wall -Wextra -std=c99 -o editor.exe main.c graphics.c editor.c
    if %ERRORLEVEL% equ 0 (
        echo.
        echo [SUCCESS] Compilation successful!
        echo           Run 'editor.exe' to start the application.
    ) else (
        echo.
        echo [ERROR] Compilation failed.
    )
    goto end
)

if exist C:\msys64\ucrt64\bin\gcc.exe (
    echo [+] Found MSYS2 UCRT64 GCC. Compiling...
    C:\msys64\ucrt64\bin\gcc.exe -Wall -Wextra -std=c99 -o editor.exe main.c graphics.c editor.c
    if %ERRORLEVEL% equ 0 (
        echo.
        echo [SUCCESS] Compilation successful!
        echo           Run 'editor.exe' to start the application.
    ) else (
        echo.
        echo [ERROR] Compilation failed.
    )
    goto end
)

:: 3. Search for MSVC cl.exe
where cl >nul 2>nul
if %ERRORLEVEL% equ 0 (
    echo [+] Found MSVC cl.exe. Compiling...
    cl /W4 main.c graphics.c editor.c /Fe:editor.exe
    if %ERRORLEVEL% equ 0 (
        echo.
        echo [SUCCESS] Compilation successful!
        echo           Run 'editor.exe' to start the application.
    ) else (
        echo.
        echo [ERROR] Compilation failed.
    )
    goto end
)

echo [-] No C compiler (gcc or cl) was automatically detected in your PATH.
echo.
echo Please:
echo   1. Ensure MinGW/MSYS2 is installed and added to your Environment Variables, or
echo   2. Run this project inside VS Code with a configured compiler, or
echo   3. Compile manually using:
echo      gcc -o editor.exe main.c graphics.c editor.c
echo.

:end
echo.
pause
