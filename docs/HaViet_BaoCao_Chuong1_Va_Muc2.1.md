# Phần báo cáo & chuẩn bị bảo vệ của Đinh Hà Việt (A53790)

> Tài liệu đã cập nhật theo hướng cải tiến chốt cuối của nhóm: **DFS cải tiến (ưu tiên ô gần đích theo khoảng cách Manhattan + cắt đoạn đi vòng `shortenPath()`)** và username **`@minh2401`** của Vũ Tuấn Minh.

---

## CHƯƠNG 1. ĐẶT VẤN ĐỀ

### 1.1. Mục tiêu đề tài
Trong thực tế và trong môn Cấu trúc dữ liệu và giải thuật, bài toán tìm đường đi trong mê cung mô phỏng trực tiếp bài toán tìm đường trên đồ thị dạng lưới (grid graph) như điều hướng robot, tìm đường trong trò chơi hoặc quy hoạch lộ trình trong không gian có vật cản.

Mục tiêu của đề tài **02 – Tìm đường đi trong mê cung (`02_Maze`)** gồm:
1. Xây dựng chương trình bằng ngôn ngữ **C++17** đọc bản đồ mê cung từ tệp văn bản bất kỳ (kể cả dữ liệu mới khi bảo vệ) và kiểm tra chặt chẽ tính hợp lệ của dữ liệu đầu vào.
2. Tự cài đặt và minh họa hai thuật toán cơ bản là **Tìm kiếm theo chiều rộng (BFS)** và **Tìm kiếm theo chiều sâu (DFS)** khử đệ quy, tránh lặp vô hạn trên các đường vòng và dừng đúng khi đích bị bao kín.
3. Đề xuất và cài đặt **một thuật toán cải tiến** là **DFS cải tiến** (kết hợp ưu tiên ô gần đích theo khoảng cách Manhattan và cắt đoạn đi vòng `shortenPath()`) nhằm giảm số ô phải khảo sát hoặc rút ngắn đường mà DFS tìm được; đồng thời kiểm chứng đường đi không xuyên tường, không đi chéo và không ra ngoài biên bằng `verifyPath()`.
4. Hiển thị trực quan kết quả, **phân biệt rõ các ô đã khảo sát (có thể dẫn vào ngõ cụt)** với **các ô thực sự thuộc đường đi cuối cùng**, ngay cả khi hai thuật toán tìm được hai đường có cùng số bước.
5. So sánh định lượng ba phiên bản (BFS, DFS gốc, DFS cải tiến) trên các bản đồ kích thước `10 × 10`, `30 × 30` và `50 × 50` (số bước, số ô đã xét và thời gian chạy loại trừ đọc tệp và hiển thị), kèm phân tích ảnh hưởng thứ tự duyệt 4 hướng và tách đóng góp (*ablation study*).

### 1.2. Dữ liệu đầu vào (Input)
- Dòng đầu tiên gồm hai số nguyên dương `R C` là số hàng và số cột của mê cung.
- `R` dòng tiếp theo, mỗi dòng gồm đúng `C` ký tự thuộc tập `{ '#', '.', 'S', 'E' }`: `#` là tường, `.` là ô trống, `S` là điểm xuất phát (**đúng 1**), `E` là điểm đích (**đúng 1**).
- Báo lỗi rõ ràng cho **9 trường hợp dữ liệu sai**: không mở được tệp, dòng kích thước sai/không dương, thiếu/thừa hàng dữ liệu, độ dài hàng khác `C`, ký tự lạ ngoài `# . S E`, thiếu `S`, thiếu `E`, dư `S` hoặc dư `E`.

### 1.3. Dữ liệu đầu ra (Output)
- **Nếu tệp sai định dạng**: in `[LOI DU LIEU]` kèm mã lỗi (`LoadStatus`) và mô tả cụ thể — tách biệt hoàn toàn với mê cung hợp lệ nhưng không có lối ra.
- **Nếu tệp hợp lệ nhưng không có lối ra**: in `[KHONG CO LOI RA]`, số bước `-1`, số ô đã xét, thời gian chạy và bản đồ các ô đã khảo sát.
- **Nếu tìm thấy đường đi**: giữ nguyên `S` và `E`, đánh dấu `*` cho đường đi cuối cùng và `+` cho ô đã khảo sát nhưng không thuộc đường đi; in dãy hướng (`U/D/L/R` và tiếng Việt), dãy tọa độ, số bước (`số ô trên đường đi - 1`), số ô đã xét và thời gian chạy (`ms`, loại trừ đọc tệp & in kết quả).

### 1.4. Ví dụ minh họa (`sample.txt`)
```text
3 4          Ban do ket qua ('*' duong di, '+' da xet, giu nguyen S/E):
S..#           S**#
.#..           +#**
...E           ++.E

Huong di : R R D R D (Phai -> Phai -> Xuong -> Phai -> Xuong)
So buoc  : 5 buoc (di qua 6 o tinh ca S va E; o S chua tao buoc)
```

---

## MỤC 2.1. PHÂN TÍCH CHỨC NĂNG, ĐỌC/KIỂM TRA DỮ LIỆU & HIỂN THỊ

- **`src/maze_types.h`**: hợp đồng dữ liệu dùng chung (`Point`, `Maze`, `LoadStatus`, `LoadResult`, `PathResult`, hằng hướng `DIR_DR`, `DIR_DC`, `DIR_CHAR`, `DEFAULT_DIR_ORDER = RDLU`).
- **`src/maze_io.h / .cpp` (`#2` — Đinh Hà Việt)**: đọc tệp (cắt `'\r'` Windows, bỏ qua dòng trống cuối tệp), kiểm tra 9 lỗi đầu vào, xây dựng bản đồ hiển thị 2 lớp (`+` trước, `*` đè lên, giữ nguyên `S`/`E`), chuyển hướng đi & in bảng so sánh.
- **`src/main.cpp` (`#2` — Đinh Hà Việt)**: menu CLI tương tác & tham số dòng lệnh (`./maze_app`, `./maze_app data/sample.txt`, `./maze_app data/maze50_0.txt LURD`, `./maze_app bench 200`, `./maze_app --demo-errors`), tự động kết nối module qua `__has_include`.
- **`src/bfs.h / .cpp` (`#3` — Nguyễn Văn Kiên `@VanKi3n`)**: BFS gốc + `verifyPath()`.
- **`src/dfs.h / .cpp` + `src/benchmark.h / .cpp` (`#4` — Nguyễn Hữu Đạt `@huudat-droid`)**: DFS khử đệ quy (`std::vector<Frame>`) + Benchmark median 200 lần + Ablation CSV.
- **`src/improved.h / .cpp` + `src/test_runner.cpp` (`#5` — Vũ Tuấn Minh `@minh2401`)**: DFS cải tiến (ưu tiên Manhattan + `shortenPath()`), `data/custom/` & kiểm thử tự động (22/22 PASS).

---

## KỊCH BẢN THUYẾT TRÌNH 2 PHÚT MỞ ĐẦU (ĐINH HÀ VIỆT)

- **0:00 – 0:30**: Chào thầy/cô, giới thiệu nhóm 4 thành viên, đề tài 02 (`02_Maze`), C++17, quản lý GitHub (Issue, nhánh riêng, PR).
- **0:30 – 1:10**: Nêu input/output, 9 lỗi đầu vào, phân biệt `[LOI DU LIEU]` vs `[KHONG CO LOI RA]`, phân biệt `+` vs `*`, giữ nguyên `S`/`E`.
- **1:10 – 2:00**: Demo trực tiếp: `data/invalid.txt` → `data/blocked.txt` → `data/sample.txt` (hoặc `--demo-errors`) → chuyển lời cho **Nguyễn Văn Kiên (`@VanKi3n`)** trình bày BFS.

---

## 5 CÂU HỎI VẤN ĐÁP & CÂU TRẢ LỜI MẪU

1. **Em phụ trách phần nào?** — Em làm IO, bắt 9 lỗi đầu vào (`maze_io.h/.cpp`), hiển thị `*`/`+`/hướng đi, menu `main.cpp`, quản lý `data/`, `README.md`, tổng hợp báo cáo & Slide.
2. **Phân biệt file sai dữ liệu với không có lối ra thế nào?** — Tách `LoadStatus` (lỗi tệp) với `PathResult.found` (kết quả thuật toán). Chỉ khi `LoadStatus == OK` mới chạy tìm đường; khi đó `found == false` in `[KHONG CO LOI RA]`, `steps = -1`.
3. **Tại sao `sample.txt` đi qua 6 ô nhưng là 5 bước?** — Ô xuất phát `S` chưa tạo bước di chuyển → `steps = path.size() - 1 = 6 - 1 = 5`.
4. **Xử lý xuống dòng Windows `\r\n` thế nào?** — Gọi `stripCR()` xóa `'\r'` cuối dòng sau mỗi `std::getline()` để không lệch độ dài hàng.
5. **Thừa dòng trống cuối tệp thì sao?** — Bỏ qua các dòng rỗng (`isBlankLine`) sau `R` hàng và chỉ báo `ROW_COUNT_MISMATCH` nếu còn dòng chứa ký tự thật.
