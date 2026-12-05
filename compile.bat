@echo off
echo ============================================
echo hackv2 — Fortnite external cheat builder
echo ============================================
echo.

rem Detect compiler
set "MSVC="
where cl >nul && set "MSVC=yes"
where g++ >nul && set "GPP=yes"

if defined MSVC (
    echo Using MSVC cl.exe...
    cl /O2 /Fe:hackv2.exe main.cpp psapi user32 kernel32 advapi32
    if errorlevel 1 (
        echo.
        echo [ERROR] MSVC compilation failed.
        echo Make sure you have Visual Studio Build Tools installed.
        pause
        exit /b 1
    )
    echo.
    echo Build successful: hackv2.exe created.
    pause
    exit /b 0
)

if defined GPP (
    echo Using g++ MinGW...
    g++ -O2 -o hackv2.exe main.cpp -lpsapi -luser32 -lkernel32 -ladvapi32
    if errorlevel 1 (
        echo.
        echo [ERROR] g++ compilation failed.
        echo Make sure MinGW is in your PATH.
        pause
        exit /b 1
    )
    echo.
    echo Build successful: hackv2.exe created.
    pause
    exit /b 0
)

echo.
echo No compatible compiler found.
echo.
echo To build with MSVC: Install Visual Studio or Build Tools.
echo To build with g++: Install MinGW and ensure 'g++' is in PATH.
echo.
pause
exit /b 1