#include "dfs.h"
#include <algorithm>
#include <chrono>
#include <stack>
#include <utility>
using namespace std;
PathResult solveDFS(const Maze& maze, const array<int, 4>& dirOrder) {
    auto startTime = chrono::steady_clock::now();
    PathResult res;
    res.algoName = "DFS";
    int rows = maze.rows;
    int cols = maze.cols;
    res.visited.assign(rows, vector<bool>(cols, false));
    vector<vector<Point>> parent(rows, vector<Point>(cols));
    stack<pair<Point, Point>> st;
    st.push({maze.start, maze.start});
    while (!st.empty()) {
        Point curr = st.top().first;
        Point from = st.top().second;
        st.pop();
        if (res.visited[curr.r][curr.c]) continue;
        res.visited[curr.r][curr.c] = true;
        parent[curr.r][curr.c] = from;
        res.visitedCount++;
        if (curr == maze.end) {
            res.found = true;
            break;
        }
        for (int i = 3; i >= 0; --i) {
            int d = dirOrder[i];
            int nr = curr.r + DIR_DR[d];
            int nc = curr.c + DIR_DC[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                maze.grid[nr][nc] != '#' && !res.visited[nr][nc]) {
                st.push({{nr, nc}, curr});
            }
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
