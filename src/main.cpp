#include "maze_io.h"
#include "maze_types.h"
#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// Tu dong ket noi module cua cac thanh vien khi file header duoc merge vao main
#if __has_include("bfs.h")
  #include "bfs.h"
  #define HAS_BFS 1
#else
  #define HAS_BFS 0
#endif

#if __has_include("dfs.h")
  #include "dfs.h"
  #define HAS_DFS 1
#else
  #define HAS_DFS 0
#endif

#if __has_include("improved.h")
  #include "improved.h"
  #define HAS_IMPROVED 1
#else
  #define HAS_IMPROVED 0
#endif

#if __has_include("benchmark.h")
  #include "benchmark.h"
  #define HAS_BENCHMARK 1
#else
  #define HAS_BENCHMARK 0
#endif

namespace {

std::string trimPath(std::string s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r')) s.erase(s.begin());
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.pop_back();
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        s = s.substr(1, s.size() - 2);
    }
    return s;
}

bool parseDirOrderStr(const std::string& raw, std::array<int, 4>& out, std::string& label) {
    if (raw.size() != 4) return false;
    bool used[4] = {false, false, false, false};
    label.clear();
    for (size_t i = 0; i < 4; ++i) {
        char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(raw[i])));
        int idx = -1;
        if (ch == 'U') idx = 0;
        else if (ch == 'D') idx = 1;
        else if (ch == 'L') idx = 2;
        else if (ch == 'R') idx = 3;
        if (idx == -1 || used[idx]) return false;
        used[idx] = true;
        out[i] = idx;
        label.push_back(ch);
    }
    return true;
}

void showMenu() {
    std::cout << "\n============================================================\n";
    std::cout << "  BTL CTDL&GT - DE 02: TIM DUONG DI TRONG ME CUNG (02_Maze)\n";
    std::cout << "  Huong cai tien: DFS cai tien (Manhattan + shortenPath)\n";
    std::cout << "============================================================\n";
    std::cout << "  1. Doc & kiem tra mot tep me cung (in ban do goc / bao loi)\n";
    std::cout << "  2. Chay & so sanh BFS / DFS goc / DFS cai tien tren mot tep\n";
    std::cout << "  3. Demo nhanh cac ca loi du lieu vs ban do hop le (blocked)\n";
    std::cout << "  4. Chay Benchmark & Ablation (xuat CSV)\n";
    std::cout << "  5. Xem trang thai tich hop module cua 4 thanh vien\n";
    std::cout << "  0. Thoat\n";
    std::cout << "------------------------------------------------------------\n";
    std::cout << "Chon chuc nang: ";
}

void inspectPath(const std::string& rawPath) {
    std::string path = trimPath(rawPath);
    if (path.empty()) return;

    LoadResult lr = loadMaze(path);
    if (lr.status != LoadStatus::OK) {
        printLoadError(path, lr);
        return;
    }
    std::cout << "\n[HOP LE] Doc tep thanh cong: " << path << "\n";
    printRawMaze(lr.maze);
}

void solvePath(const std::string& rawPath,
               const std::array<int, 4>& dirOrder = DEFAULT_DIR_ORDER,
               const std::string& dirLabel = "RDLU") {
    std::string path = trimPath(rawPath);
    if (path.empty()) return;

    LoadResult lr = loadMaze(path);
    if (lr.status != LoadStatus::OK) {
        printLoadError(path, lr);
        return;
    }

    std::cout << "\n[HOP LE] Ban do dau vao (thu tu duyet: " << dirLabel << "):\n";
    printRawMaze(lr.maze);

    std::vector<PathResult> results;
    [[maybe_unused]] bool showGrid = (lr.maze.rows <= 30 && lr.maze.cols <= 30);
    [[maybe_unused]] const auto& orderRef = dirOrder;

#if HAS_BFS
    PathResult bfsRes = solveBFS(lr.maze);
    printMazeResult(lr.maze, bfsRes, showGrid, true);
    results.push_back(bfsRes);
#else
    std::cout << "\n[Cho tich hop] Module BFS (Issue #3 - Van Kien @VanKi3n) chua duoc merge.\n";
#endif

#if HAS_DFS
    PathResult dfsRes = solveDFS(lr.maze, orderRef);
    printMazeResult(lr.maze, dfsRes, showGrid, true);
    results.push_back(dfsRes);
#else
    std::cout << "\n[Cho tich hop] Module DFS (Issue #4 - Huu Dat @huudat-droid) chua duoc merge.\n";
#endif

#if HAS_IMPROVED
    PathResult impRes = solveDFSImproved(lr.maze, orderRef, true, true);
    printMazeResult(lr.maze, impRes, showGrid, true);
    results.push_back(impRes);
#else
    std::cout << "\n[Cho tich hop] Module DFS cai tien (Issue #5 - Tuan Minh @minh2401) chua duoc merge.\n";
#endif

    if (!results.empty()) {
        printComparisonTable(results, path + " [" + dirLabel + "]");
    }
}

void runSingleFileInspect() {
    std::cout << "Nhap duong dan tep (vd: data/sample.txt): ";
    std::string path;
    std::getline(std::cin, path);
    inspectPath(path);
}

void runSingleFileSolve() {
    std::cout << "Nhap duong dan tep (vd: data/sample.txt): ";
    std::string path;
    std::getline(std::cin, path);
    std::cout << "Thu tu duyet 4 huong (RDLU / DRUL / LURD / ULDR, Enter = RDLU): ";
    std::string orderStr;
    std::getline(std::cin, orderStr);
    std::array<int, 4> order = DEFAULT_DIR_ORDER;
    std::string label = "RDLU";
    if (!trimPath(orderStr).empty() && !parseDirOrderStr(trimPath(orderStr), order, label)) {
        std::cout << "[Canh bao] Thu tu khong hop le, dung mac dinh RDLU.\n";
        order = DEFAULT_DIR_ORDER;
        label = "RDLU";
    }
    solvePath(path, order, label);
}

void runErrorDemos() {
    std::vector<std::string> cases = {
        "data/sample.txt",
        "data/blocked.txt",
        "data/cycle.txt",
        "data/invalid.txt",
        "data/custom/invalid_dup_s.txt",
        "data/custom/invalid_dup_e.txt",
        "data/custom/invalid_missing_e.txt",
        "data/custom/invalid_char.txt",
        "data/custom/invalid_len.txt",
        "data/custom/invalid_extra_row.txt",
        "data/custom/invalid_dims.txt",
        "data/khong_ton_tai.txt"
    };

    std::cout << "\n=== DEMO PHAN BIET LOI DU LIEU VS BAN DO HOP LE ===\n";
    for (const std::string& p : cases) {
        LoadResult lr = loadMaze(p);
        if (lr.status != LoadStatus::OK) {
            std::cout << "[LOI DU LIEU] " << p << " -> "
                      << loadStatusToString(lr.status) << ": " << lr.message << "\n";
        } else {
            std::cout << "[HOP LE]      " << p << " ("
                      << lr.maze.rows << "x" << lr.maze.cols
                      << ", S=(" << lr.maze.start.r << "," << lr.maze.start.c << ")"
                      << ", E=(" << lr.maze.end.r << "," << lr.maze.end.c << "))\n";
        }
    }
}

void runBenchmarkMenu([[maybe_unused]] int runs = 200) {
#if HAS_BENCHMARK
    runBenchmark(runs);
#else
    std::cout << "\n[Cho tich hop] Module Benchmark (Issue #4 - Huu Dat @huudat-droid) chua duoc merge.\n";
#endif
}

void showModuleStatus() {
    std::cout << "\n=== TRANG THAI TICH HOP MODULE ===\n";
    std::cout << "  - IO / Validation / Display (#2 - Ha Viet @haviet120407-lab) : DA SAN SANG\n";
    std::cout << "  - BFS & verifyPath          (#3 - Van Kien @VanKi3n)        : " << (HAS_BFS ? "DA SAN SANG" : "CHO MERGE") << "\n";
    std::cout << "  - DFS (vector<Frame>)       (#4 - Huu Dat @huudat-droid)    : " << (HAS_DFS ? "DA SAN SANG" : "CHO MERGE") << "\n";
    std::cout << "  - Benchmark & Ablation      (#4 - Huu Dat @huudat-droid)    : " << (HAS_BENCHMARK ? "DA SAN SANG" : "CHO MERGE") << "\n";
    std::cout << "  - DFS cai tien (shortenPath)(#5 - Tuan Minh @minh2401)      : " << (HAS_IMPROVED ? "DA SAN SANG" : "CHO MERGE") << "\n";
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc >= 2) {
        std::string arg1 = argv[1];
        if (arg1 == "--demo-errors") {
            runErrorDemos();
            return 0;
        }
        if (arg1 == "bench") {
            int runs = 200;
            if (argc >= 3) {
                try {
                    runs = std::stoi(argv[2]);
                    if (runs <= 0) runs = 200;
                } catch (...) {
                    runs = 200;
                }
            }
            runBenchmarkMenu(runs);
            return 0;
        }
        std::array<int, 4> order = DEFAULT_DIR_ORDER;
        std::string label = "RDLU";
        if (argc >= 3 && !parseDirOrderStr(argv[2], order, label)) {
            std::cout << "[Canh bao] Thu tu '" << argv[2] << "' khong hop le, dung mac dinh RDLU.\n";
            order = DEFAULT_DIR_ORDER;
            label = "RDLU";
        }
        solvePath(arg1, order, label);
        return 0;
    }

    while (true) {
        showMenu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Vui long nhap so hop le!\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: runSingleFileInspect(); break;
            case 2: runSingleFileSolve();   break;
            case 3: runErrorDemos();        break;
            case 4: runBenchmarkMenu(200);  break;
            case 5: showModuleStatus();     break;
            case 0:
                std::cout << "Tam biet!\n";
                return 0;
            default:
                std::cout << "Lua chon khong hop le, vui long thu lai.\n";
        }
    }
    return 0;
}
