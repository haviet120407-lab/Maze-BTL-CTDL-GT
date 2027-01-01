#pragma once
#include <array>
#include <string>
#include <vector>

struct Point {
    int r = -1, c = -1;
    bool operator==(const Point& o) const { return r == o.r && c == o.c; }
    bool operator!=(const Point& o) const { return !(*this == o); }
};

struct Maze {
    int rows = 0, cols = 0;
    std::vector<std::string> grid; // Chi gom '#', '.', 'S', 'E'
    Point start, end;
};

enum class LoadStatus {
    OK,
    FILE_OPEN_ERROR,
    BAD_DIMENSIONS,
    ROW_COUNT_MISMATCH,
    ROW_LENGTH_MISMATCH,
    INVALID_CHAR,
    MISSING_START,
    MISSING_END,
    MULTIPLE_START,
    MULTIPLE_END
};

struct LoadResult {
    LoadStatus status = LoadStatus::OK;
    std::string message; // Thong bao loi cu the
    Maze maze;
};

struct PathResult {
    std::string algoName;
    bool found = false;
    int steps = -1;                         // = path.size() - 1 neu found, nguoc lai -1
    int visitedCount = 0;                   // So o da khao sat
    double runtimeMs = 0.0;                 // CHI do thoi gian thuat toan (loai IO)
    std::vector<Point> path;                // Tu S den E
    std::vector<std::vector<bool>> visited; // Danh dau o da khao sat
};

// Hang so 4 huong di chuyen (khong di cheo):
//   0 = U (-1, 0) Len | 1 = D (1, 0) Xuong | 2 = L (0, -1) Trai | 3 = R (0, 1) Phai
constexpr int DIR_DR[4] = {-1, 1, 0, 0};
constexpr int DIR_DC[4] = {0, 0, -1, 1};
constexpr char DIR_CHAR[4] = {'U', 'D', 'L', 'R'};

// Thu tu duyet mac dinh: RDLU (Phai -> Xuong -> Trai -> Len)
constexpr std::array<int, 4> DEFAULT_DIR_ORDER = {3, 1, 2, 0};

// Quy uoc hien thi tren ban do ket qua:
//   'S' = xuat phat | 'E' = dich | '#' = tuong | '.' = chua xet
//   '*' = thuoc duong di cuoi cung | '+' = da khao sat nhung KHONG thuoc duong di
