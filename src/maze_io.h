#pragma once
#include "maze_types.h"
#include <string>
#include <vector>

// Chuyen ma loi LoadStatus sang ten ngan de hien thi / kiem thu
std::string loadStatusToString(LoadStatus status);

// Doc va kiem tra tinh hop le cua tep me cung (bat du 9 loi dau vao)
LoadResult loadMaze(const std::string& filePath);

// Tao ban do ket qua: giu nguyen 'S' va 'E', '*' la duong di, '+' la o da khao sat
// (nhung khong thuoc duong di cuoi cung)
std::vector<std::string> buildResultGrid(const Maze& maze, const PathResult& res);

// Chuyen day toa do thanh chuoi huong ngan (vd: "R R D R D")
std::string pathToDirectionsCompact(const std::vector<Point>& path);

// Chuyen day toa do thanh mo ta huong tieng Viet (vd: "Phai -> Phai -> Xuong")
std::string pathToDirectionsVietnamese(const std::vector<Point>& path);

// In ban do goc (de xem du lieu dau vao)
void printRawMaze(const Maze& maze);

// In day du ket qua cua mot thuat toan (phan biet ro KHONG CO LOI RA voi LOI DU LIEU)
void printMazeResult(const Maze& maze, const PathResult& res,
                     bool showGrid = true, bool showPath = true);

// In thong bao loi du lieu (khac voi truong hop me cung hop le nhung khong co loi ra)
void printLoadError(const std::string& filePath, const LoadResult& loadRes);

// In bang so sanh giua cac thuat toan tren cung mot ban do
void printComparisonTable(const std::vector<PathResult>& results,
                          const std::string& caseName);
