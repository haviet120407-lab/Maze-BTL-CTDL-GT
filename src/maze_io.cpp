#include "maze_io.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

bool isBlankLine(const std::string& s) {
    for (char ch : s) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

void stripCR(std::string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

char stepToChar(const Point& a, const Point& b) {
    int dr = b.r - a.r;
    int dc = b.c - a.c;
    if (dr == -1 && dc == 0) return 'U';
    if (dr == 1 && dc == 0)  return 'D';
    if (dr == 0 && dc == -1) return 'L';
    if (dr == 0 && dc == 1)  return 'R';
    return '?';
}

std::string charToVietnamese(char d) {
    switch (d) {
        case 'U': return "Len";
        case 'D': return "Xuong";
        case 'L': return "Trai";
        case 'R': return "Phai";
        default:  return "Khong hop le";
    }
}

} // namespace

std::string loadStatusToString(LoadStatus status) {
    switch (status) {
        case LoadStatus::OK:                  return "OK";
        case LoadStatus::FILE_OPEN_ERROR:     return "FILE_OPEN_ERROR";
        case LoadStatus::BAD_DIMENSIONS:      return "BAD_DIMENSIONS";
        case LoadStatus::ROW_COUNT_MISMATCH:  return "ROW_COUNT_MISMATCH";
        case LoadStatus::ROW_LENGTH_MISMATCH: return "ROW_LENGTH_MISMATCH";
        case LoadStatus::INVALID_CHAR:        return "INVALID_CHAR";
        case LoadStatus::MISSING_START:       return "MISSING_START";
        case LoadStatus::MISSING_END:         return "MISSING_END";
        case LoadStatus::MULTIPLE_START:      return "MULTIPLE_START";
        case LoadStatus::MULTIPLE_END:        return "MULTIPLE_END";
        default:                              return "UNKNOWN_ERROR";
    }
}

LoadResult loadMaze(const std::string& filePath) {
    LoadResult res;
    std::ifstream fin(filePath);
    if (!fin.is_open()) {
        res.status = LoadStatus::FILE_OPEN_ERROR;
        res.message = "Khong mo duoc tep: " + filePath;
        return res;
    }

    // 1. Doc kich thuoc R C o dong dau tien
    std::string headerLine;
    if (!std::getline(fin, headerLine)) {
        res.status = LoadStatus::BAD_DIMENSIONS;
        res.message = "Tep rong, thieu dong khai bao kich thuoc (rows cols).";
        return res;
    }
    stripCR(headerLine);

    std::istringstream hs(headerLine);
    int R = 0, C = 0;
    std::string extraToken;
    if (!(hs >> R >> C) || (hs >> extraToken) || R <= 0 || C <= 0) {
        res.status = LoadStatus::BAD_DIMENSIONS;
        res.message = "Dong kich thuoc khong hop le (can dung 2 so nguyen duong: rows cols).";
        return res;
    }

    // 2. Doc tung hang va kiem tra do dai, ky tu, dem S/E
    Maze m;
    m.rows = R;
    m.cols = C;
    m.grid.reserve(static_cast<size_t>(R));

    int countS = 0;
    int countE = 0;
    std::string line;

    for (int r = 0; r < R; ++r) {
        if (!std::getline(fin, line)) {
            res.status = LoadStatus::ROW_COUNT_MISMATCH;
            res.message = "Thieu hang du lieu: khai bao " + std::to_string(R) +
                          " hang nhung chi doc duoc " + std::to_string(r) + " hang.";
            return res;
        }
        stripCR(line);

        if (static_cast<int>(line.size()) != C) {
            res.status = LoadStatus::ROW_LENGTH_MISMATCH;
            res.message = "Do dai hang " + std::to_string(r) + " la " +
                          std::to_string(line.size()) + ", khong khop so cot khai bao (" +
                          std::to_string(C) + ").";
            return res;
        }

        for (int c = 0; c < C; ++c) {
            char ch = line[static_cast<size_t>(c)];
            if (ch != '#' && ch != '.' && ch != 'S' && ch != 'E') {
                res.status = LoadStatus::INVALID_CHAR;
                res.message = "Phat hien ky tu la '" + std::string(1, ch) +
                              "' tai (hang " + std::to_string(r) + ", cot " +
                              std::to_string(c) + "). Chi chap nhan '#', '.', 'S', 'E'.";
                return res;
            }
            if (ch == 'S') {
                ++countS;
                m.start = {r, c};
            } else if (ch == 'E') {
                ++countE;
                m.end = {r, c};
            }
        }
        m.grid.push_back(line);
    }

    // 3. Kiem tra co hang du lieu du thua khong (bo qua dong trong cuoi tep)
    int extraRowIdx = R;
    while (std::getline(fin, line)) {
        stripCR(line);
        if (!isBlankLine(line)) {
            res.status = LoadStatus::ROW_COUNT_MISMATCH;
            res.message = "Thua hang du lieu: khai bao " + std::to_string(R) +
                          " hang nhung van con du lieu o hang " + std::to_string(extraRowIdx) + ".";
            return res;
        }
        ++extraRowIdx;
    }

    // 4. Kiem tra so luong diem xuat phat S va dich E
    if (countS == 0) {
        res.status = LoadStatus::MISSING_START;
        res.message = "Ban do thieu diem xuat phat 'S'.";
        return res;
    }
    if (countS > 1) {
        res.status = LoadStatus::MULTIPLE_START;
        res.message = "Ban do co " + std::to_string(countS) +
                      " diem xuat phat 'S' (chi duoc phep dung 1).";
        return res;
    }
    if (countE == 0) {
        res.status = LoadStatus::MISSING_END;
        res.message = "Ban do thieu diem dich 'E'.";
        return res;
    }
    if (countE > 1) {
        res.status = LoadStatus::MULTIPLE_END;
        res.message = "Ban do co " + std::to_string(countE) +
                      " diem dich 'E' (chi duoc phep dung 1).";
        return res;
    }

    res.status = LoadStatus::OK;
    res.message = "Doc tep hop le.";
    res.maze = std::move(m);
    return res;
}

std::vector<std::string> buildResultGrid(const Maze& maze, const PathResult& res) {
    std::vector<std::string> out = maze.grid;

    // Buoc 1: Danh dau cac o da khao sat bang '+' (khong ghi de '#', 'S', 'E')
    if (static_cast<int>(res.visited.size()) == maze.rows) {
        for (int r = 0; r < maze.rows; ++r) {
            if (static_cast<int>(res.visited[static_cast<size_t>(r)].size()) != maze.cols) {
                continue;
            }
            for (int c = 0; c < maze.cols; ++c) {
                if (res.visited[static_cast<size_t>(r)][static_cast<size_t>(c)] &&
                    out[static_cast<size_t>(r)][static_cast<size_t>(c)] == '.') {
                    out[static_cast<size_t>(r)][static_cast<size_t>(c)] = '+';
                }
            }
        }
    }

    // Buoc 2: Danh dau cac o thuoc duong di cuoi cung bang '*' (giu nguyen 'S', 'E')
    for (const Point& p : res.path) {
        if (p.r < 0 || p.r >= maze.rows || p.c < 0 || p.c >= maze.cols) {
            continue;
        }
        char& cell = out[static_cast<size_t>(p.r)][static_cast<size_t>(p.c)];
        if (cell != 'S' && cell != 'E') {
            cell = '*';
        }
    }

    // Dam bao tuyet doi giu nguyen S va E
    out[static_cast<size_t>(maze.start.r)][static_cast<size_t>(maze.start.c)] = 'S';
    out[static_cast<size_t>(maze.end.r)][static_cast<size_t>(maze.end.c)] = 'E';
    return out;
}

std::string pathToDirectionsCompact(const std::vector<Point>& path) {
    if (path.size() < 2) return "";
    std::string dirs;
    dirs.reserve(path.size() * 2);
    for (size_t i = 1; i < path.size(); ++i) {
        if (i > 1) dirs.push_back(' ');
        dirs.push_back(stepToChar(path[i - 1], path[i]));
    }
    return dirs;
}

std::string pathToDirectionsVietnamese(const std::vector<Point>& path) {
    if (path.size() < 2) return "(khong co buoc di chuyen)";
    std::ostringstream oss;
    for (size_t i = 1; i < path.size(); ++i) {
        if (i > 1) oss << " -> ";
        oss << charToVietnamese(stepToChar(path[i - 1], path[i]));
    }
    return oss.str();
}

void printRawMaze(const Maze& maze) {
    std::cout << "Kich thuoc: " << maze.rows << " x " << maze.cols
              << " | S=(" << maze.start.r << "," << maze.start.c << ")"
              << " | E=(" << maze.end.r << "," << maze.end.c << ")\n";
    for (const std::string& row : maze.grid) {
        std::cout << "  " << row << "\n";
    }
}

void printLoadError(const std::string& filePath, const LoadResult& loadRes) {
    std::cout << "\n[LOI DU LIEU] Tep: " << filePath << "\n"
              << "  Ma loi  : " << loadStatusToString(loadRes.status) << "\n"
              << "  Chi tiet: " << loadRes.message << "\n"
              << "  (Luu y: Day la loi dinh dang tep, KHONG phai me cung khong co loi ra.)\n";
}

void printMazeResult(const Maze& maze, const PathResult& res,
                     bool showGrid, bool showPath) {
    std::cout << "\n------------------------------------------------------------\n";
    std::cout << "Thuat toan : " << res.algoName << "\n";
    if (!res.found) {
        std::cout << "Trang thai : [KHONG CO LOI RA] (ban do hop le nhung E khong toi duoc tu S)\n";
        std::cout << "So buoc    : -1\n";
        std::cout << "So o da xet: " << res.visitedCount << "\n";
        std::cout << "Thoi gian  : " << std::fixed << std::setprecision(4) << res.runtimeMs << " ms (khong gom IO)\n";
        if (showGrid) {
            std::cout << "\nBan do cac o da khao sat ('+' da xet, '.' chua xet, giu nguyen S/E):\n";
            auto view = buildResultGrid(maze, res);
            for (const std::string& row : view) {
                std::cout << "  " << row << "\n";
            }
        }
        return;
    }

    int cellCount = static_cast<int>(res.path.size());
    int steps = res.steps >= 0 ? res.steps : (cellCount > 0 ? cellCount - 1 : -1);
    std::cout << "Trang thai : TIM THAY LOI RA\n";
    std::cout << "So buoc    : " << steps << " (di qua " << cellCount << " o tinh ca S va E)\n";
    std::cout << "So o da xet: " << res.visitedCount << "\n";
    std::cout << "Thoi gian  : " << std::fixed << std::setprecision(4) << res.runtimeMs << " ms (khong gom IO)\n";

    if (showGrid) {
        std::cout << "\nBan do ket qua ('S' dau, 'E' dich, '*' duong di, '+' da xet ngoai duong di):\n";
        auto view = buildResultGrid(maze, res);
        for (const std::string& row : view) {
            std::cout << "  " << row << "\n";
        }
    }

    if (showPath) {
        if (steps <= 60) {
            std::cout << "\nHuong di (ngan): " << pathToDirectionsCompact(res.path) << "\n";
            std::cout << "Huong di (VN)  : " << pathToDirectionsVietnamese(res.path) << "\n";
            std::cout << "Day toa do     : ";
            for (size_t i = 0; i < res.path.size(); ++i) {
                if (i > 0) std::cout << " -> ";
                std::cout << "(" << res.path[i].r << "," << res.path[i].c << ")";
            }
            std::cout << "\n";
        } else {
            std::cout << "\nHuong di (ngan): " << pathToDirectionsCompact(res.path) << "\n";
            std::cout << "(Duong di dai " << steps << " buoc — an toa do chi tiet de gon man hinh.)\n";
        }
    }
}

void printComparisonTable(const std::vector<PathResult>& results,
                          const std::string& caseName) {
    std::cout << "\n=== BANG SO SANH: " << caseName << " ===\n";
    std::cout << std::left
              << std::setw(24) << "Thuat toan"
              << std::setw(14) << "Trang thai"
              << std::setw(10) << "So buoc"
              << std::setw(14) << "So o da xet"
              << std::setw(14) << "Thoi gian(ms)"
              << "\n";
    std::cout << std::string(76, '-') << "\n";
    for (const PathResult& r : results) {
        std::cout << std::left
                  << std::setw(24) << r.algoName
                  << std::setw(14) << (r.found ? "Tim thay" : "Khong co")
                  << std::setw(10) << r.steps
                  << std::setw(14) << r.visitedCount
                  << std::setw(14) << std::fixed << std::setprecision(4) << r.runtimeMs
                  << "\n";
    }
    std::cout << std::string(76, '=') << "\n";
}
