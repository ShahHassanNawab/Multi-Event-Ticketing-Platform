@echo off
title Multi-Event Ticketing Platform
cd /d "%~dp0"

echo ==========================================
echo     MULTI-EVENT TICKETING PLATFORM
echo ==========================================
echo.

echo [1/3] Checking C++ compiler...

where g++ >nul 2>nul
if errorlevel 1 (
    echo ERROR: g++ was not found.
    echo Please check your MinGW installation and PATH.
    pause
    exit /b 1
)

echo.
echo [2/3] Compiling project...
echo.

g++ -std=c++17 -O2 -Wall -Wextra -Iinclude -Ibenchmarks src/main.cpp src/DatasetLoader.cpp src/Array.cpp src/LinkedList.cpp src/BST.cpp src/AVL.cpp benchmarks/Benchmark.cpp -o TicketPlatform.exe

if errorlevel 1 (
    echo.
    echo ERROR: Compilation failed!
    pause
    exit /b 1
)

echo.
echo Compilation successful!
echo.
echo [3/3] Starting application...
echo.

TicketPlatform.exe

echo.
echo ==========================================
echo          GENERATING BENCHMARK GRAPHS
echo ==========================================
echo.

if exist benchmarks\results.csv (
    python benchmarks\generate_graphs.py

    if errorlevel 1 (
        echo.
        echo WARNING: Graph generation failed.
        echo Check Python, pandas and matplotlib installation.
    )
) else (
    echo No benchmark results found.
    echo Run the benchmark first to generate results.csv.
)

echo.
echo ==========================================
echo             PROCESS COMPLETE
echo ==========================================
pause