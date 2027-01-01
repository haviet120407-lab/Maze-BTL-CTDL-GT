@echo off
setlocal enabledelayedexpansion
echo === Bien dich BTL CTDL^&GT - De 02 (Maze) ===

set SRCS=src\main.cpp src\maze_io.cpp
if exist src\bfs.cpp set SRCS=!SRCS! src\bfs.cpp
if exist src\dfs.cpp set SRCS=!SRCS! src\dfs.cpp
if exist src\benchmark.cpp set SRCS=!SRCS! src\benchmark.cpp
if exist src\improved.cpp set SRCS=!SRCS! src\improved.cpp

echo Dang bien dich: !SRCS!
g++ -std=c++17 -O2 -Wall -Wextra !SRCS! -o maze_app.exe
if errorlevel 1 (
    echo [LOI] Bien dich that bai!
    exit /b 1
)
echo [OK] Da tao maze_app.exe. Chay bang: maze_app.exe hoac maze_app.exe data\sample.txt
