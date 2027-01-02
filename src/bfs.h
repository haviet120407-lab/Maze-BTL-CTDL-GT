#pragma once
#include "maze_types.h"

// BFS: luon cho duong di ngan nhat
PathResult solveBFS(const Maze& maze);

// Kiem tra duong di: dung dau S, cuoi E, trong ban do,
// khong xuyen tuong, moi buoc 1 o (khong cheo), khong lap o
bool verifyPath(const Maze& maze, const std::vector<Point>& path);
