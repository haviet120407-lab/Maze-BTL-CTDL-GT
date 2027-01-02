#pragma once
#include "maze_types.h"
PathResult solveDFS(const Maze& maze,
                    const std::array<int, 4>& dirOrder = DEFAULT_DIR_ORDER);
