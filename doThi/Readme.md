# Đường Đi Ngắn Nhất Trên Đồ Thị: Dijkstra, Bellman-Ford và Floyd-Warshall

Đồ án môn **Phân tích và thiết kế thuật toán** — Khoa Công nghệ Thông tin, Trường Đại học Mở TP.HCM (**Nhóm 9**).  
Dự án cài đặt, kiểm chứng tay và đánh giá thực nghiệm 5 thuật toán tìm đường đi ngắn nhất trên đồ thị có hướng, có trọng số dương.

## 1. Các thuật toán cài đặt

| Bài toán | Thuật toán | Cấu trúc dữ liệu | Độ phức tạp (tổng quát) | Thưa ($M = 3N$) | Dày ($M = N(N-1)/4$) | Trọng số âm |
| --- | --- | --- | --- | --- | --- | --- |
| Một nguồn | Dijkstra mảng | Danh sách kề, mảng `dist`, `visited` | $\Theta(V^2)$ | $\Theta(V^2)$ | $\Theta(V^2)$ | Không |
| Một nguồn | Dijkstra Min-Heap (`priority_queue`) | Danh sách kề, min-heap (xóa lười) | $O((V + E)\log V)$ | $O(V \log V)$ | $O(V^2 \log V)$ | Không |
| Một nguồn | Bellman-Ford | Danh sách kề | $O(V \cdot E)$ | $O(V^2)$ | $O(V^3)$ | Có |
| Mọi cặp | Floyd-Warshall | Ma trận kề $(N+1) \times (N+1)$ | $\Theta(V^3)$ | $\Theta(V^3)$ | $\Theta(V^3)$ | Có |
| Mọi cặp | $N$ lần Dijkstra Min-Heap | Danh sách kề, min-heap | $O(V(V + E)\log V)$ | $O(V^2 \log V)$ | $O(V^3 \log V)$ | Không |

**Lưu ý phạm vi cài đặt:**
- Đỉnh nguồn của bài toán một nguồn cố định là đỉnh `1`.
- Chỉ tính khoảng cách ngắn nhất (`INF = 10^18`, kiểu `long long`), chưa cài truy vết đường đi.
- Trọng số đều dương (`1` đến `100`), nên bản cài đặt Bellman-Ford trong `benchMack.cpp` chạy đủ $V - 1$ lượt (không dừng sớm) và chưa kiểm tra chu trình âm.
- Bộ sinh dữ liệu không loại cạnh bội; ma trận khởi tạo của Floyd-Warshall giữ cạnh có trọng số nhỏ nhất.

## 2. Cấu trúc thư mục dự án

```text
├── doThi.sln             # Solution Visual Studio 2022
├── doThi.vcxproj         # Tệp cấu hình dự án C++
├── doThi.cpp             # Chương trình kiểm chứng thuật toán trên dữ liệu mẫu test.txt
├── TuDongSinhDoThi.cpp   # Sinh tự động 80 bộ test (40 thưa, 40 dày) bằng mt19937, seed 123456789
├── benchMack.cpp         # Chạy 5 thuật toán, đo thời gian bằng std::chrono và xuất results.csv
├── test.txt              # Đồ thị mẫu chạy tay (5 đỉnh, 6 cạnh có hướng)
├── results.csv           # Dữ liệu gốc thời gian chạy (ms) của 80 bộ test
└── tests/                # Thư mục chứa 80 file đồ thị kiểm thử tự động (N từ 10 đến 500)
```

## 3. Môi trường thực nghiệm & yêu cầu

- **Hệ điều hành:** Windows 11 (khuyến nghị Windows 10/11; nếu chạy trên Linux/macOS cần tạo sẵn thư mục `tests/` trước khi chạy `TuDongSinhDoThi.cpp`).
- **Phần cứng đo thực nghiệm:** CPU AMD Ryzen, RAM 16,0 GB.
- **Trình biên dịch:** Microsoft (R) C/C++ Optimizing Compiler Version `19.44.35225` (Visual Studio 2022 Community `v17.14.29`, lệnh `cl`) hoặc `g++` (MinGW/Linux/macOS) hỗ trợ **C++17**.
- **Đo thời gian:** `std::chrono::high_resolution_clock`, quy đổi sang mili-giây (`ms`).

## 4. Hướng dẫn biên dịch và chạy

### Cách 1: Chạy trực tiếp trên Visual Studio 2022 (Khuyến nghị)
Mở `doThi.sln` và chọn cấu hình **`Debug | x64`**. Do mỗi tệp chương trình có hàm `main()` riêng, chỉ bật đúng **1 tệp `.cpp`** tại một thời điểm (**Chuột phải vào file** → **Properties** → **General** → **Excluded From Build**):

- **Sinh lại bộ dữ liệu test (`TuDongSinhDoThi.cpp`):** đặt `TuDongSinhDoThi.cpp` = **No**, các file `.cpp` còn lại = **Yes** → `Ctrl + F5`.
- **Chạy đo hiệu năng (`benchMack.cpp`):** đặt `benchMack.cpp` = **No**, các file `.cpp` còn lại = **Yes** → `Ctrl + F5`.
- **Chạy kiểm chứng trên `test.txt` (`doThi.cpp`):** đặt `doThi.cpp` = **No**, các file `.cpp` còn lại = **Yes** → `Ctrl + F5`.

### Cách 2: Chạy bằng Developer PowerShell for VS 2022 (trình biên dịch `cl`)
> **Lưu ý:** Khi dùng Visual Studio trên Windows mà chưa cài MinGW, máy sẽ có lệnh **`cl`** thay vì `g++`. Ngoài ra, Windows PowerShell 5.1 **không hỗ trợ toán tử `&&`** — hãy chạy tách từng dòng (hoặc nối bằng `;`).

Mở **Developer PowerShell for VS 2022**, `cd` vào thư mục chứa file `.cpp` (ví dụ `doThi\doThi`) rồi chạy từng bước:

```powershell
# 1. Sinh lại 80 file test vào thư mục tests/
cl /std:c++17 /EHsc TuDongSinhDoThi.cpp
.\TuDongSinhDoThi.exe

# 2. Đo thời gian thực thi và xuất results.csv
cl /std:c++17 /EHsc benchMack.cpp
.\benchMack.exe

# 3. Kiểm chứng trên test.txt (nếu có dùng file doThi.cpp)
cl /std:c++17 /EHsc doThi.cpp
.\doThi.exe
```

### Cách 3: Chạy bằng `g++` (MinGW trên Windows / Linux / macOS)
Chỉ dùng cách này khi máy đã cài sẵn `g++` (kiểm tra bằng lệnh `g++ --version`).

**Trên Linux / macOS (Bash/Zsh):**
```bash
# Tạo sẵn thư mục tests/ nếu chưa có
mkdir -p tests

# 1. Sinh lại 80 file test vào thư mục tests/
g++ -std=c++17 TuDongSinhDoThi.cpp -o TuDongSinhDoThi && ./TuDongSinhDoThi

# 2. Đo thời gian thực thi và xuất results.csv
g++ -std=c++17 benchMack.cpp -o benchMack && ./benchMack

# 3. Kiểm chứng trên test.txt (nếu có dùng file doThi.cpp)
g++ -std=c++17 doThi.cpp -o doThi && ./doThi
```

**Trên Windows PowerShell (đã cài MinGW, không dùng `&&`):**
```powershell
# 1. Sinh lại 80 file test vào thư mục tests/
g++ -std=c++17 TuDongSinhDoThi.cpp -o TuDongSinhDoThi.exe; .\TuDongSinhDoThi.exe

# 2. Đo thời gian thực thi và xuất results.csv
g++ -std=c++17 benchMack.cpp -o benchMack.exe; .\benchMack.exe

# 3. Kiểm chứng trên test.txt (nếu có dùng file doThi.cpp)
g++ -std=c++17 doThi.cpp -o doThi.exe; .\doThi.exe
```

## 5. Định dạng dữ liệu

### Đầu vào (`test.txt` và các file trong `tests/`)
- Dòng đầu tiên: `N M` (số đỉnh và số cạnh).
- `M` dòng tiếp theo: `u v w` (cạnh có hướng $u \to v$, trọng số $w \in [1, 100]$, $u \neq v$).
- Đồ thị mẫu `test.txt`: `N = 5`, `M = 6` với các cạnh `1→2 (3)`, `1→3 (7)`, `2→4 (5)`, `3→4 (2)`, `3→5 (4)`, `4→5 (9)`. Kết quả từ đỉnh `1`: `dist = [0, 3, 7, 8, 11]`.
- Tập `tests/`: sinh bằng `mt19937` với seed cố định `123456789` gồm 8 cỡ $N \in \{10, 50, 100, 150, 200, 300, 400, 500\}$, mỗi cỡ 5 bộ cho mỗi loại (**tổng 80 file**):
  - **Đồ thị thưa (40 file):** $M = 3N$ (30 → 1.500 cạnh).
  - **Đồ thị dày (40 file):** $M = N(N - 1)/4$ (22 → 62.375 cạnh).

### Đầu ra đo hiệu năng (`results.csv`)
Gồm 80 dòng dữ liệu và 9 cột: `Type`, `N`, `M`, `Sample`, `Dijkstra_Array_ms`, `Dijkstra_Heap_ms`, `Bellman_Ford_ms`, `Floyd_Warshall_ms`, `N_Dijkstra_ms`.

## 6. Tóm tắt kết quả thực nghiệm (tại $N = 500$)

Số liệu là trung bình của 5 bộ dữ liệu (mỗi bộ đo 1 lần, đơn vị `ms`); độ dốc $\alpha$ ước lượng bằng hồi quy tuyến tính $\ln T$ theo $\ln N$ với $N \ge 100$:

| Bài toán | Thuật toán | Thưa — TB (ms) | Dày — TB (ms) | Độ dốc (thưa / dày) |
| --- | --- | --- | --- | --- |
| Một nguồn | Dijkstra mảng | 184,82 | 210,18 | 1,90 / 2,06 |
| Một nguồn | Dijkstra Min-Heap | **1,63** | **7,86** | 0,99 / 1,40 |
| Một nguồn | Bellman-Ford | 28,17 | 687,17 | 1,99 / 3,12 |
| Mọi cặp | Floyd-Warshall | 5.681,66 | 15.215,02 | 2,93 / 3,13 |
| Mọi cặp | $N$ lần Dijkstra Min-Heap | **793,27** | **4.126,56** | 1,81 / 2,48 |

- **Một nguồn:** Dijkstra Min-Heap nhanh nhất từ $N \ge 100$; tại $N = 500$ nhanh hơn Dijkstra mảng 113 lần (thưa) và 27 lần (dày), nhanh hơn Bellman-Ford 17 lần (thưa) và 87 lần (dày).
- **Mọi cặp:** Floyd-Warshall nhanh hơn ở $N \le 50$; từ $N = 100$, $N$ lần Dijkstra Heap vượt lên và nhanh hơn 7,2 lần (thưa) và 3,7 lần (dày) tại $N = 500$.

## 7. Thông tin nhóm thực hiện

- **Học phần:** Phân tích và thiết kế thuật toán — Khoa Công nghệ Thông tin, Trường Đại học Mở TP.HCM
- **Giảng viên hướng dẫn:** ThS. Dương Thái Bảo
- **Nhóm thực hiện:** Nhóm 9
  - **Nguyễn Văn Thành Trung** — MSSV: `2551010238`
  - **Hoàng Lê Tiến Dũng** — MSSV: `2551010033`
  - **Lê Xuân Hiếu** — MSSV: `2551010066`