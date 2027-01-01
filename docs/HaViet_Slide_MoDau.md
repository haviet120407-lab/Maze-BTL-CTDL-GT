# Nội dung Slide mở đầu — Đinh Hà Việt (A53790) | 2 phút

> Dựng thành **3 slide gọn, ít chữ, cỡ chữ ≥ 18pt** để mở màn bài thuyết trình 10 phút của nhóm.

---

## Slide 1 — Trang bìa
- **Trường Đại học Thăng Long — Khoa Công nghệ Thông tin**
- **BÀI TẬP LỚN: CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT**
- **Đề tài 02: Tìm đường đi trong mê cung (`02_Maze`)**
- Thành viên nhóm:
  - A53790 — **Đinh Hà Việt** *(Trưởng nhóm | IO, Kiểm tra dữ liệu, Hiển thị & GitHub)*
  - A53499 — **Nguyễn Văn Kiên** *(BFS gốc & `verifyPath`)*
  - A53850 — **Nguyễn Hữu Đạt** *(DFS khử đệ quy, Thứ tự hướng & Benchmark)*
  - A53764 — **Vũ Tuấn Minh** (`@minh2401` | *DFS cải tiến: ưu tiên Manhattan + `shortenPath()` & Bộ kiểm thử*)
- GitHub: `https://github.com/haviet120407-lab/Maze-BTL-CTDL-GT`

*Lời dẫn (0:00 – 0:25):* Chào thầy/cô và các bạn. Nhóm em gồm 4 thành viên, trình bày đề tài 02 – Tìm đường đi trong mê cung bằng C++17, quản lý toàn bộ mã nguồn trên GitHub theo Issue, nhánh riêng và Pull Request.

---

## Slide 2 — Bài toán, dữ liệu vào/ra & quy ước hiển thị
- **Đầu vào (`rows cols` + lưới ký tự):**
  - `#` tường | `.` ô trống | `S` xuất phát (đúng 1) | `E` đích (đúng 1)
- **Kiểm tra 9 lỗi đầu vào** (`loadMaze`):
  - Không mở được tệp | Sai kích thước `R C` | Thiếu / thừa hàng
  - Sai độ dài hàng (`!= C`) | Ký tự lạ | Thiếu / dư `S` hoặc `E`
  - Tự xử lý xuống dòng Windows `\r\n` & dòng trống cuối tệp
- **Đầu ra trực quan & phân biệt rõ:**
  - `[LOI DU LIEU]` ≠ `[KHONG CO LOI RA]` (vd: `blocked.txt`: `S#E`)
  - Giữ nguyên `S`, `E` | `*` đường đi cuối cùng | `+` ô đã khảo sát (ngoài lời giải)
  - 4 hướng (không đi chéo): `U / D / L / R` | Số bước = `số ô - 1`

*Lời dẫn (0:25 – 1:10):* Trình bày nhanh input/output và nhấn mạnh chương trình phân biệt rõ 2 thứ dễ nhầm: file sai dữ liệu vs file hợp lệ nhưng bị chặn, cũng như phân biệt ô đã khảo sát (`+`) với đường đi thực tế (`*`).

---

## Slide 3 — Kiến trúc chương trình & Demo nhanh phần IO
- **Khung mô-đun C++17** (giao tiếp qua `src/maze_types.h`):
  - `maze_io` + `main.cpp` (Hà Việt `@haviet120407-lab`) ↔ `bfs` (Văn Kiên `@VanKi3n`) ↔ `dfs` + `benchmark` (Hữu Đạt `@huudat-droid`) ↔ `improved` + `test_runner` (Tuấn Minh `@minh2401`)
- **Chèn ảnh chụp màn hình demo trực tiếp:**
  - Kết quả chạy `maze_app.exe --demo-errors` (bắt đủ 9 lỗi vs `sample.txt`, `blocked.txt`, `cycle.txt`)
  - Kết quả đọc `data/sample.txt` (`3 × 4`, `S=(0,0)`, `E=(2,3)`)

*Lời dẫn (1:10 – 2:00):* Mở terminal chạy nhanh `maze_app.exe --demo-errors` và `maze_app.exe data/sample.txt` → chuyển lời cho **Văn Kiên** trình bày thuật toán BFS!
