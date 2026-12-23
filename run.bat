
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
echo Starting application...
echo.

TicketPlatform.exe

echo.
echo ==========================================
echo       GENERATE BENCHMARK GRAPHS?
echo ==========================================
echo.

if not exist benchmarks\results.csv (
    echo No benchmark results found.
    echo Please run the benchmark first.
    goto finish
)

echo Do you want to generate benchmark graphs?
choice /C YN /M "Select Yes or No"

if errorlevel 2 goto skip
if errorlevel 1 goto generate

:generate
echo.
echo Generating benchmark graphs...
echo.

python benchmarks\generate_graphs.py

if errorlevel 1 (
    echo.
    echo ERROR: Graph generation failed!
    echo Check Python, pandas and matplotlib.
    goto finish
)

echo.
echo Graphs generated successfully!
echo Location: benchmarks\graphs
goto finish

:skip
echo.
echo Graph generation skipped.

:finish
echo.
echo ==========================================
echo             PROCESS COMPLETE
echo ==========================================
pause
