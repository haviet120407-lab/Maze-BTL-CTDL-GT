# BTL Cấu trúc dữ liệu và giải thuật — Đề 02: Tìm đường đi trong mê cung (`02_Maze`)

Trường Đại học Thăng Long — Khoa Công nghệ thông tin  
Ngôn ngữ: **C++ (C++17)**  
Hướng cải tiến đã chốt: **DFS cải tiến (ưu tiên ô gần đích theo khoảng cách Manhattan + cắt đoạn đi vòng `shortenPath()`)**

## 1. Thành viên nhóm & phân công (GitHub Issues)

| MSSV | Họ và tên | GitHub | Issue | Phần việc phụ trách | Nhánh GitHub |
| --- | --- | --- | --- | --- | --- |
| A53790 | Đinh Hà Việt *(Trưởng nhóm)* | `@haviet120407-lab` | #2, #7, #8 | Đọc file, bắt lỗi đầu vào (9 lỗi), hiển thị (`*`, `+`, giữ nguyên `S`/`E`), menu `main.cpp`, quản lý `data/`, `README.md`, tổng hợp báo cáo PDF & Slide | `feature/io-display` |
| A53499 | Nguyễn Văn Kiên | `@VanKi3n` | #3 | Thuật toán **BFS** gốc (`std::queue`), truy vết đường ngắn nhất & hàm kiểm chứng `verifyPath()` (6 điều kiện) | `feature/bfs` |
| A53850 | Nguyễn Hữu Đạt | `@huudat-droid` | #4 | Thuật toán **DFS** khử đệ quy (`std::vector<Frame>`), khảo sát thứ tự 4 hướng & **Benchmark / Ablation** (median 200 lần, loại trừ IO) | `feature/dfs-benchmark` |
| A53764 | Vũ Tuấn Minh | `@minh2401` | #5 | **DFS cải tiến** (`shortenPath()` + `solveDFSImproved()` bật/tắt độc lập Manhattan & cắt vòng), `data/custom/` & `test_runner.cpp` (22/22 PASS) | `feature/improved-tests` |

## 2. Cấu trúc thư mục

```text
Maze-BTL-CTDL-GT/
├── .gitignore
├── README.md
├── build.bat
├── data/                    # Bộ dữ liệu mẫu 02_Maze của giảng viên + data/custom/
├── src/
│   ├── maze_types.h         # Hợp đồng dữ liệu chung + DIR_DR/DIR_DC/DEFAULT_DIR_ORDER (RDLU)
│   ├── maze_io.h / .cpp     # [#2 - Hà Việt] Đọc tệp (CRLF), validate 9 lỗi, hiển thị bản đồ & hướng đi
│   ├── main.cpp             # [#2 - Hà Việt] Menu CLI + tham số dòng lệnh (tự kết nối module qua __has_include)
│   ├── bfs.h / .cpp         # [#3 - Văn Kiên] BFS gốc + verifyPath()
│   ├── dfs.h / .cpp         # [#4 - Hữu Đạt] DFS khử đệ quy (std::vector<Frame>) + đổi dirOrder
│   ├── benchmark.h / .cpp   # [#4 - Hữu Đạt] Đo median 200 lần bằng steady_clock + ablation CSV
│   ├── improved.h / .cpp    # [#5 - Tuấn Minh] DFS cải tiến: ưu tiên Manhattan + shortenPath()
│   └── test_runner.cpp      # [#5 - Tuấn Minh] Bộ kiểm thử tự động (22/22 PASS)
├── results/                 # benchmark.csv, ablation.csv & ảnh chụp demo
└── docs/                    # Báo cáo PDF (5 chương), Slide thuyết trình & tài liệu nháp cũ
```

## 3. Biên dịch & chạy chương trình (`g++` C++17)

```bash
# 1. Chạy riêng phần IO & menu của Hà Việt (trước khi 3 bạn merge):
g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp src/maze_io.cpp -o maze_app.exe
./maze_app.exe
./maze_app.exe --demo-errors

# 2. Khi cả 4 module đã merge vào main:
g++ -std=c++17 -O2 -Wall src/main.cpp src/maze_io.cpp src/bfs.cpp src/dfs.cpp src/benchmark.cpp src/improved.cpp -o maze_app.exe

# Menu tương tác hoặc chạy nhanh 1 tệp bất kỳ / đổi thứ tự hướng:
./maze_app.exe
./maze_app.exe data/sample.txt
./maze_app.exe data/maze50_0.txt LURD

# Chạy Benchmark & Ablation xuất CSV (results/benchmark.csv, results/ablation.csv):
./maze_app.exe bench 200

# 3. Biên dịch & chạy bộ kiểm thử tự động (22/22 PASS):
g++ -std=c++17 -O2 -Wall src/test_runner.cpp src/maze_io.cpp src/bfs.cpp src/dfs.cpp src/improved.cpp -o test_runner.exe
./test_runner.exe
```

## 4. Quy ước dữ liệu & hiển thị

- Ký tự đầu vào hợp lệ: `#` (tường), `.` (ô trống), `S` (xuất phát — đúng 1), `E` (đích — đúng 1).
- Ký tự kết quả: giữ nguyên `S` và `E`, `*` = ô thuộc đường đi cuối cùng, `+` = ô đã khảo sát nhưng không thuộc đường đi.
- Hướng di chuyển (4 hướng, không đi chéo): `U` (Lên), `D` (Xuống), `L` (Trái), `R` (Phải). Thứ tự mặc định: **`RDLU`**.
- Phân biệt rõ **`[LOI DU LIEU]`** (file sai định dạng) với **`[KHONG CO LOI RA]`** (file hợp lệ nhưng đích bị chặn như `blocked.txt`).
- Ví dụ `sample.txt` (`3 x 4`): lối đi `R R D R D` → **5 bước** (đi qua 6 ô tính cả `S` và `E`).

## 5. Quy trình làm việc trên GitHub

1. Kéo `main` mới nhất: `git pull origin main`
2. Tạo nhánh riêng theo bảng trên (không push trực tiếp code đang dở lên `main`).
3. Commit bằng tài khoản cá nhân, gắn số Issue (ví dụ: `feat(bfs): implement queue BFS and verifyPath (#3)`).
4. Mở **Pull Request** ghi `Closes #X`, nhờ ít nhất 1 thành viên khác review rồi mới Merge.
