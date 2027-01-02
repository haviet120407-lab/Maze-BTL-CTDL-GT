#include "benchmark.h"
#include "dfs.h"
#include "maze_io.h"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>

#if __has_include("bfs.h")
#include "bfs.h"
#define CO_BFS
#endif
#if __has_include("improved.h")
#include "improved.h"
#define CO_CAI_TIEN
#endif
using namespace std;
template <class Func>
void doVaGhi(ofstream& out, const string& file, const string& ten,
             const string& thuTu, int runs, Func chay) {
    PathResult res;
    vector<double> times;
    for (int i = 0; i < runs; i++) {
        auto t1 = chrono::steady_clock::now();
        res = chay();
        auto t2 = chrono::steady_clock::now();
        times.push_back(chrono::duration<double, micro>(t2 - t1).count());
    }
    sort(times.begin(), times.end());
    double trungVi = (times[(runs - 1) / 2] + times[runs / 2]) / 2;
    out << file << ',' << ten << ',' << thuTu << ',' << (res.found ? "Yes" : "No") << ','
        << res.steps << ',' << res.visitedCount << ',' << trungVi << '\n';
}
void runBenchmark(int runs) {
    if (runs <= 0) runs = 200;
    filesystem::create_directories("results");
    ofstream bench("results/benchmark.csv");
    ofstream ablation("results/ablation.csv");
    if (!bench || !ablation) {
        cout << "Khong ghi duoc tep CSV\n";
        return;
    }
    string header = "File,Algorithm,Order,Found,Path_Steps,Visited_Cells,Median_Time_us\n";
    bench << header;
    ablation << header;
    vector<string> files = {"sample", "blocked", "cycle",
                            "maze10_0", "maze10_1", "maze10_2",
                            "maze30_0", "maze30_1", "maze30_2",
                            "maze50_0", "maze50_1", "maze50_2"};
    vector<pair<string, array<int, 4>>> orders = {
        {"RDLU", {3, 1, 2, 0}},
        {"DRUL", {1, 3, 0, 2}},
        {"LURD", {2, 0, 3, 1}},
        {"ULDR", {0, 2, 1, 3}}};
    for (const string& name : files) {
        string path = "data/" + name + ".txt";
        LoadResult load = loadMaze(path);
        if (load.status != LoadStatus::OK) {
            printLoadError(path, load);
            continue;
        }
        Maze maze = load.maze;

#ifdef CO_BFS
        doVaGhi(bench, name, "BFS", "RDLU", runs, [&] { return solveBFS(maze); });
#endif
        for (const auto& order : orders) {
            string ten = order.first;
            array<int, 4> dirs = order.second;
            auto dfs = [&] { return solveDFS(maze, dirs); };
            doVaGhi(bench, name, "DFS", ten, runs, dfs);
            doVaGhi(ablation, name, "DFS", ten, runs, dfs);

#ifdef CO_CAI_TIEN
            auto caHai = [&] { return solveDFSImproved(maze, dirs, true, true); };
            doVaGhi(bench, name, "DFS_Improved", ten, runs, caHai);
            doVaGhi(ablation, name, "DFS_Manhattan", ten, runs,
                    [&] { return solveDFSImproved(maze, dirs, true, false); });
            doVaGhi(ablation, name, "DFS_Shorten", ten, runs,
                    [&] { return solveDFSImproved(maze, dirs, false, true); });
            doVaGhi(ablation, name, "DFS_Both", ten, runs, caHai);
#endif
        }
    }
    cout << "Da ghi results/benchmark.csv va results/ablation.csv\n";
}
