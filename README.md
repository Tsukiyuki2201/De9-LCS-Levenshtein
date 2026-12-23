# Đề 9: Dãy con chung dài nhất (LCS) và Khoảng cách chỉnh sửa (Levenshtein Distance)

**Môn học:** Phân tích và Thiết kế Thuật toán — Khoa Công nghệ Thông tin, Trường Đại học Mở TP. Hồ Chí Minh  
**Giảng viên hướng dẫn:** Dương Thái Bảo  
**Nhóm thực hiện:**
- Nguyễn Minh Hoàng (MSSV: `2551010079`)
- Bùi Quang Huy (MSSV: `2551010083`)

---

## 1. Cấu trúc thư mục

- `main.cpp`: Chương trình chính cài đặt đủ 8 giải thuật (4 mức cho LCS và 4 mức cho Levenshtein: Vét cạn, Đệ quy có ghi nhớ Top-Down, Quy hoạch động bảng Bottom-Up, Quy hoạch động tối ưu bộ nhớ `O(min(m, n))`) kèm Menu đọc dữ liệu từ tệp.
- `gen_tests.cpp`: Chương trình sinh bộ 121 tệp dữ liệu kiểm thử vào thư mục `tests/` với seed cố định (`srand(42)`).
- `Benchmark.cpp`: Chương trình kiểm thử tính đúng, đo thời gian thực thi (ms) và đếm số phép toán cơ bản (`ops`), xuất số liệu thô ra `results.csv`.
- `plot.py`: Script Python đọc `results.csv` và tự động vẽ 10 đồ thị độ phức tạp vào thư mục `charts/`.
- `tests/`: Thư mục chứa 121 tệp dữ liệu kiểm thử (`.txt`).
- `results.csv`: Bảng số liệu thực nghiệm thô (560 dòng kết quả).
- `charts/`: Thư mục chứa 10 đồ thị độ phức tạp (`.png`).
- `practice/`: 3 bài luyện tập trực tuyến trên LeetCode (`1143`, `72`, `1092`) gồm mã nguồn C++ và ảnh chụp kết quả `Accepted`.
- `BaoCao.pdf`: Báo cáo bài tập lớn hoàn chỉnh.
- `Slide.pptx` / `Slide.pdf`: Slide thuyết trình bài tập lớn.

---

## 2. Định dạng tệp dữ liệu kiểm thử (`tests/*.txt`)

Mỗi tệp kiểm thử gồm đúng 2 dòng:
- **Dòng 1:** Chuỗi `X` (độ dài `m`)
- **Dòng 2:** Chuỗi `Y` (độ dài `n`)

Quy ước đặt tên tệp: `<nhóm>_n<kích_thước>_<loại>_<số_thứ_tự>.txt`
- `lcs_exp`: 8 mức kích thước (`4, 6, 8, 10, 12, 14, 16, 18`) cho LCS Vét cạn (40 tệp).
- `lev_exp`: 8 mức kích thước (`4, 5, 6, 7, 8, 9, 10, 11`) cho Levenshtein Vét cạn (40 tệp).
- `dp`: 8 mức kích thước (`100, 200, 400, 600, 800, 1000, 1500, 2000`) cho các giải thuật Quy hoạch động (40 tệp).
- Mỗi mức gồm 5 bộ dữ liệu trên bảng chữ cái DNA `{A, C, G, T}`: 3 ngẫu nhiên (`random_1..3`), 1 tốt nhất (`best_1`, `X == Y`), 1 xấu nhất (`worst_1`, `X` toàn `'A'`, `Y` toàn `'C'`).
- `small_check.txt`: Bộ kiểm thử tính đúng (`kitten` và `sitting`, đáp án chuẩn: `LCS = 4`, `Levenshtein = 3`).

---

## 3. Hướng dẫn biên dịch và chạy lại thực nghiệm

### Yêu cầu môi trường
- Trình biên dịch C++17: **Visual Studio 2022 (MSVC, cấu hình `Release x64`)** hoặc **`g++ -O2`**.
- **Python 3** kèm thư viện **`matplotlib`** (`python -m pip install matplotlib`).

### Cách 1: Chạy bằng dòng lệnh (`g++` + `python`)

1. **Sinh lại bộ 121 tệp kiểm thử (seed cố định `42`):**
   ```bash
   g++ -O2 -std=c++17 gen_tests.cpp -o gen_tests
   ./gen_tests
   ```

2. **Chạy chương trình chính (Menu đọc tệp kiểm thử):**
   ```bash
   g++ -O2 -std=c++17 main.cpp -o main
   ./main
   ```
   *(Khi chương trình yêu cầu nhập tên tệp, nhập ví dụ: `tests/small_check.txt` hoặc `tests/dp_n1000_random_1.txt`)*

3. **Chạy kiểm thử tính đúng và đo đạc thực nghiệm (xuất `results.csv`):**
   ```bash
   g++ -O2 -std=c++17 Benchmark.cpp -o benchmark
   ./benchmark
   ```

4. **Tự động vẽ 10 đồ thị độ phức tạp từ `results.csv` (xuất vào `charts/`):**
   ```bash
   python plot.py
   ```

### Cách 2: Chạy bằng Visual Studio (MSVC trên Windows)
1. Mở project trong Visual Studio và chuyển cấu hình biên dịch sang **`Release`** / **`x64`** *(quan trọng để đo đúng hiệu năng và tránh tràn Stack khi đệ quy Top-Down ở `n = 2000`)*.
2. Giữ lại duy nhất tệp `.cpp` cần chạy (`gen_tests.cpp`, `main.cpp`, hoặc `Benchmark.cpp`) và **Exclude From Project** các tệp `.cpp` còn lại để tránh lỗi trùng hàm `main()`.
3. Bấm **Local Windows Debugger (F5)** để biên dịch và chạy.
4. Mở Terminal (PowerShell/CMD) tại thư mục dự án và chạy `python plot.py` để sinh lại 10 biểu đồ trong `charts/`.
