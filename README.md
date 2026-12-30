# BTL Cấu trúc dữ liệu và giải thuật — Đề 02: Tìm đường đi trong mê cung (`02_Maze`)

Trường Đại học Thăng Long — Khoa Công nghệ thông tin  
Ngôn ngữ: **C++ (C++17)**  
Kế hoạch hoàn thiện: **31/12/2026 – 01/01/2027**

## 1. Thành viên nhóm & phân công (GitHub Issues)

| MSSV | Họ và tên | GitHub | Issue | Phần việc phụ trách | Nhánh đề xuất |
| --- | --- | --- | --- | --- | --- |
| A53790 | Đinh Hà Việt *(Trưởng nhóm)* | `@haviet120407-lab` | #2, #7 | Đọc file, bắt lỗi đầu vào (9 lỗi), hiển thị kết quả (`*`, `+`, giữ nguyên `S`/`E`), menu `main.cpp`, quản lý `data/`, `README.md`, review & merge PR | `feature/io-display` |
| A53499 | Nguyễn Văn Kiên | `@VanKi3n` | #3 | Thuật toán **BFS** gốc (`std::queue`), truy vết đường đi ngắn nhất & hàm kiểm chứng `verifyPath()` | `feature/bfs` |
| A53850 | Nguyễn Hữu Đạt | `@huudat-droid` | #4 | Thuật toán **DFS** khử đệ quy (`std::stack`), khảo sát ≥2 thứ tự hướng & **Benchmark** 10×10 / 30×30 / 50×50 (loại trừ IO) | `feature/dfs-benchmark` |
| A53764 | Vũ Tuấn Minh | *(chờ thêm collaborator)* | #5 | Thuật toán **Cải tiến** (A\* Manhattan) & bộ kiểm thử tự động ≥5 ca (có ≥3 ca tự tạo, phân tích trường hợp chưa hiệu quả) | `feature/improved-tests` |

## 2. Cấu trúc thư mục dự kiến

```text
Maze-BTL-CTDL-GT/
├── README.md
├── data/                    # Bộ dữ liệu mẫu 02_Maze của giảng viên + data/custom/ tự tạo
├── src/
│   ├── maze_types.h         # Hợp đồng dữ liệu dùng chung (đã khởi tạo sẵn)
│   ├── maze_io.h / .cpp     # [#2 - Hà Việt] Đọc tệp, validate, in bản đồ & hướng đi
│   ├── main.cpp             # [#2 - Hà Việt] Menu CLI
│   ├── bfs.h / .cpp         # [#3 - Văn Kiên] BFS + verifyPath()
│   ├── dfs.h / .cpp         # [#4 - Hữu Đạt] DFS khử đệ quy + đổi thứ tự hướng
│   ├── benchmark.h / .cpp   # [#4 - Hữu Đạt] Đo thời gian (loại IO) & xuất CSV
│   ├── improved.h / .cpp    # [#5 - Tuấn Minh] Thuật toán cải tiến A* Manhattan
│   └── test_runner.cpp      # [#5 - Tuấn Minh] Kiểm thử tự động >= 5 ca
├── results/                 # benchmark.csv & ảnh chụp màn hình demo
└── docs/                    # Báo cáo PDF (5 chương) & Slide thuyết trình
```

## 3. Biên dịch & chạy chương trình (Windows / MinGW / Code::Blocks)

```bash
# Biên dịch chương trình chính (bật -O2 để đo thời gian ổn định)
g++ -std=c++17 -O2 -Wall src/main.cpp src/maze_io.cpp src/bfs.cpp src/dfs.cpp src/benchmark.cpp src/improved.cpp -o maze_app.exe
./maze_app.exe

# Biên dịch & chạy bộ kiểm thử tự động
g++ -std=c++17 -O2 -Wall src/test_runner.cpp src/maze_io.cpp src/bfs.cpp src/dfs.cpp src/improved.cpp -o test_runner.exe
./test_runner.exe
```

## 4. Quy ước hiển thị & dữ liệu

- Ký tự đầu vào hợp lệ: `#` (tường), `.` (ô trống), `S` (xuất phát — đúng 1), `E` (đích — đúng 1).
- Ký tự kết quả: giữ nguyên `S` và `E`, `*` = ô thuộc đường đi cuối cùng, `+` = ô đã khảo sát nhưng không thuộc đường đi.
- Hướng di chuyển (4 hướng, không đi chéo): `U` (Lên), `D` (Xuống), `L` (Trái), `R` (Phải).
- Phân biệt rõ **`[LOI DU LIEU]`** (file sai định dạng) với **`[KHONG CO LOI RA]`** (file hợp lệ nhưng bị chặn như `blocked.txt`).
- Ví dụ `sample.txt` (`3 x 4`): lối đi `R, R, D, R, D` → **5 bước** (đi qua 6 ô tính cả `S` và `E`).

## 5. Quy trình làm việc trên GitHub

1. Kéo `main` mới nhất: `git pull origin main`
2. Tạo nhánh riêng theo bảng trên (không push trực tiếp code đang dở lên `main`).
3. Commit bằng tài khoản cá nhân, gắn số Issue (ví dụ: `feat(bfs): implement queue BFS and verifyPath (#3)`).
4. Mở **Pull Request** ghi `Closes #X`, nhờ ít nhất 1 thành viên review rồi mới Merge.
