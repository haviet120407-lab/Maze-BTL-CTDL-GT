#include "bfs.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <queue>

using namespace std;

PathResult solveBFS(const Maze& maze) {
    auto startTime = chrono::steady_clock::now();

    PathResult res;
    res.algoName = "BFS";

    int rows = maze.rows;
    int cols = maze.cols;
    res.visited.assign(rows, vector<bool>(cols, false));
    vector<vector<Point>> parent(rows, vector<Point>(cols));

    queue<Point> q;
    q.push(maze.start);
    res.visited[maze.start.r][maze.start.c] = true;
    res.visitedCount = 1;

    while (!q.empty() && !res.found) {
        Point curr = q.front();
        q.pop();

        for (int d : DEFAULT_DIR_ORDER) {
            int nr = curr.r + DIR_DR[d];
            int nc = curr.c + DIR_DC[d];

            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (maze.grid[nr][nc] == '#' || res.visited[nr][nc]) continue;

            res.visited[nr][nc] = true;
            res.visitedCount++;
            parent[nr][nc] = curr;

            Point next{nr, nc};
            if (next == maze.end) {
                res.found = true;
                break;
            }
            q.push(next);
        }
    }

    if (res.found) {
        Point curr = maze.end;
        while (curr != maze.start) {
            res.path.push_back(curr);
            curr = parent[curr.r][curr.c];
        }
        res.path.push_back(maze.start);
        reverse(res.path.begin(), res.path.end());
        res.steps = (int)res.path.size() - 1;
    }

    auto endTime = chrono::steady_clock::now();
    res.runtimeMs = chrono::duration<double, milli>(endTime - startTime).count();
    return res;
}

bool verifyPath(const Maze& maze, const vector<Point>& path) {
    if (path.empty() || path.front() != maze.start || path.back() != maze.end) return false;

    vector<vector<bool>> used(maze.rows, vector<bool>(maze.cols, false));
    for (size_t i = 0; i < path.size(); i++) {
        Point p = path[i];
        if (p.r < 0 || p.r >= maze.rows || p.c < 0 || p.c >= maze.cols) return false;
        if (maze.grid[p.r][p.c] == '#' || used[p.r][p.c]) return false;
        if (i > 0 && abs(p.r - path[i - 1].r) + abs(p.c - path[i - 1].c) != 1) return false;
        used[p.r][p.c] = true;
    }
    return true;
}
