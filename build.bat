@echo off
:: ============================================================
::  GymStore Manager — Build Script
::  Requires g++ (MinGW) or cl.exe (MSVC) on PATH
:: ============================================================

echo [1/3] Checking for compiler...

where g++ >nul 2>&1
if %ERRORLEVEL% == 0 (
    echo   Found: g++
    echo [2/3] Compiling with GCC (C++17)...
    g++ -std=c++17 -O2 -Wall -Wextra -o GymStoreManager.exe main.cpp
    if %ERRORLEVEL% == 0 (
        echo [3/3] Build successful!  ->  GymStoreManager.exe
        echo.
        echo Run:  GymStoreManager.exe
    ) else (
        echo [ERROR] Compilation failed.
    )
    goto :EOF
)

where cl >nul 2>&1
if %ERRORLEVEL% == 0 (
    echo   Found: MSVC cl.exe
    echo [2/3] Compiling with MSVC (C++17)...
    cl /std:c++17 /EHsc /O2 /W4 /Fe:GymStoreManager.exe main.cpp
    if %ERRORLEVEL% == 0 (
        echo [3/3] Build successful!  ->  GymStoreManager.exe
    ) else (
        echo [ERROR] Compilation failed.
    )
    goto :EOF
)

where clang++ >nul 2>&1
if %ERRORLEVEL% == 0 (
    echo   Found: clang++
    echo [2/3] Compiling with Clang (C++17)...
    clang++ -std=c++17 -O2 -Wall -o GymStoreManager.exe main.cpp
    if %ERRORLEVEL% == 0 (
        echo [3/3] Build successful!  ->  GymStoreManager.exe
    ) else (
        echo [ERROR] Compilation failed.
    )
    goto :EOF
)

echo [ERROR] No C++ compiler found on PATH.
echo Please install one of:
echo   - MinGW-w64  (g++) : https://www.mingw-w64.org/downloads/
echo   - MSVC             : https://visualstudio.microsoft.com/
echo   - LLVM/Clang       : https://releases.llvm.org/
pause
