#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <algorithm>
#include <chrono>
#include <string>


using namespace std;
using namespace std::chrono;

// Giá trị vô cực đủ lớn (10^18) để biểu diễn "không có đường đi"
// Chọn long long (tối đa ~9*10^18) để tránh tràn số khi cộng dist[u] + w
const long long INF = 1e18;

// Cấu trúc lưu 1 cạnh có hướng đi tới đỉnh v với trọng số w
struct Edge {
    int v;
    long long w;
};

int n, m; // n: số đỉnh, m: số cạnh
vector<vector<Edge>> adj;              // Danh sách kề (tiết kiệm bộ nhớ cho đồ thị thưa)
vector<vector<long long>> distMatrix;  // Ma trận kề (bắt buộc cho Floyd-Warshall)

// Hàm đọc đồ thị từ file và nạp vào cả 2 cấu trúc dữ liệu
bool readGraph(const string& filePath) {
    ifstream in(filePath);
    if (!in.is_open()) return false; // Trả về false nếu không tìm thấy file hoặc lỗi quyền

    in >> n >> m;
    // Dùng assign() để xóa sạch dữ liệu đồ thị cũ và cấp phát lại kích thước mới (đánh số từ 1 đến n)
    adj.assign(n + 1, vector<Edge>());
    distMatrix.assign(n + 1, vector<long long>(n + 1, INF));

    // Khoảng cách từ một đỉnh tới chính nó luôn bằng 0
    for (int i = 1; i <= n; ++i) distMatrix[i][i] = 0;

    for (int i = 0; i < m; ++i) {
        int u, v; long long w;
        in >> u >> v >> w;
        adj[u].push_back({ v, w }); // Thêm cạnh có hướng u -> v vào danh sách kề
        // Nếu giữa u và v có nhiều cạnh (cạnh bội), giữ lại cạnh có trọng số nhỏ nhất
        distMatrix[u][v] = min(distMatrix[u][v], w);
    }
    in.close();
    return true;
}

// 1. Dijkstra cài bằng Mảng - Độ phức tạp: O(V^2)
// Phù hợp với đồ thị dày (E xấp xỉ V^2), không dùng được cho trọng số âm
double dijkstraArray() {
    auto start = high_resolution_clock::now(); // Bắt đầu bấm giờ

    vector<long long> dist(n + 1, INF);   // Mảng lưu khoảng cách ngắn nhất từ đỉnh 1
    vector<bool> visited(n + 1, false);   // Đánh dấu đỉnh đã chốt đường đi ngắn nhất
    dist[1] = 0;

    for (int i = 1; i <= n; ++i) {
        int u = -1;
        // Tìm đỉnh u chưa được thăm có dist[u] nhỏ nhất hiện tại
        for (int j = 1; j <= n; ++j)
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) u = j;

        // Nếu không còn đỉnh nào chưa thăm hoặc tất cả đều là INF -> dừng sớm
        if (u == -1 || dist[u] == INF) break;
        visited[u] = true; // Chốt đỉnh u

        // Thư giãn (Relaxation): thử đi qua u để cải thiện khoảng cách tới các đỉnh kề v
        for (auto& edge : adj[u])
            if (dist[u] + edge.w < dist[edge.v])
                dist[edge.v] = dist[u] + edge.w;
    }

    auto stop = high_resolution_clock::now(); // Dừng bấm giờ
    return duration<double, milli>(stop - start).count(); // Quy đổi thời gian sang mili-giây (ms)
}

// 2. Dijkstra tối ưu bằng Min-Heap - Độ phức tạp: O((V + E) log V)
// Rất nhanh với đồ thị thưa (E nhỏ)
double dijkstraHeap(int src = 1) {
    auto start = high_resolution_clock::now();

    vector<long long> dist(n + 1, INF);
    // Hàng đợi ưu tiên (Min-Heap): phần tử nhỏ nhất (dist nhỏ nhất) luôn nằm ở đỉnh pq.top()
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    dist[src] = 0;
    pq.push({ 0, src }); // Đẩy {khoảng cách, đỉnh nguồn}

    while (!pq.empty()) {
        auto top = pq.top(); pq.pop();
        long long d = top.first;
        int u = top.second;

        // Cơ chế Lazy Deletion: bỏ qua nếu bản ghi lấy ra từ Heap đã cũ (lớn hơn dist[u] hiện tại)
        if (d > dist[u]) continue;

        for (auto& edge : adj[u]) {
            if (dist[u] + edge.w < dist[edge.v]) {
                dist[edge.v] = dist[u] + edge.w;
                pq.push({ dist[edge.v], edge.v }); // Đẩy trạng thái mới tốt hơn vào Heap
            }
        }
    }

    auto stop = high_resolution_clock::now();
    return duration<double, milli>(stop - start).count();
}

// 3. Bellman-Ford - Độ phức tạp: O(V * E)
// Chậm hơn Dijkstra nhưng xử lý được đồ thị có trọng số âm
double bellmanFord() {
    auto start = high_resolution_clock::now();

    vector<long long> dist(n + 1, INF);
    dist[1] = 0;

    // Đường đi ngắn nhất đơn (không có chu trình) tối đa đi qua n - 1 cạnh
    // Nên chỉ cần lặp tối đa n - 1 lần để cập nhật toàn bộ cạnh
    for (int i = 1; i <= n - 1; ++i) {
        for (int u = 1; u <= n; ++u) {
            if (dist[u] == INF) continue; // Đỉnh u chưa đi tới được thì không relax được cạnh đi từ u
            for (auto& edge : adj[u]) {
                if (dist[u] + edge.w < dist[edge.v])
                    dist[edge.v] = dist[u] + edge.w;
            }
        }
    }

    auto stop = high_resolution_clock::now();
    return duration<double, milli>(stop - start).count();
}

// 4. Floyd-Warshall - Độ phức tạp: O(V^3)
// Bài toán All-Pairs: tìm đường đi ngắn nhất giữa MỌI cặp đỉnh (i, j)
double floydWarshall() {
    auto start = high_resolution_clock::now();

    // Tạo bản sao để không làm hỏng ma trận distMatrix gốc
    vector<vector<long long>> dist = distMatrix;

    // Quy hoạch động: k bắt buộc phải là vòng lặp ngoài cùng (tập đỉnh trung gian được phép dùng)
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                // Kiểm tra != INF để tránh cộng hai giá trị vô cực gây sai lệch/tràn số
                if (dist[i][k] != INF && dist[k][j] != INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    auto stop = high_resolution_clock::now();
    return duration<double, milli>(stop - start).count();
}

// 5. Chạy Dijkstra Heap N lần - Độ phức tạp: O(V * (V + E) log V)
// Giải bài toán All-Pairs giống Floyd-Warshall để so sánh hiệu năng giữa hai cách tiếp cận
double nDijkstra() {
    double total = 0;
    for (int src = 1; src <= n; ++src)
        total += dijkstraHeap(src);
    return total;
}

int main() {
    // Các mức kích thước đỉnh n và 2 loại mật độ cạnh để benchmark
    vector<int> sizes = { 10, 50, 100, 150, 200, 300, 400, 500 };
    vector<string> types = { "sparse", "dense" };

    // Mở file kết quả CSV (mở được bằng Excel/Google Sheets để vẽ biểu đồ)
    ofstream csv("results.csv");
    csv << "Type, N, M, Sample, Dijkstra_Array_ms, Dijkstra_Heap_ms, Bellman_Ford_ms, Floyd_Warshall_ms, N_Dijkstra_ms\n";

    cout << "Dang chay thuc nghiem va do thoi gian..." << endl;

    for (const string& type : types) {
        for (int size : sizes) {
            // Mỗi kích thước chạy 5 bộ test (sample 1..5) để sau đó lấy trung bình giảm sai số đo
            for (int sample = 1; sample <= 5; ++sample) {
                string filePath = "tests/" + type + "_n" + to_string(size) + "_" + to_string(sample) + ".txt";
                if (!readGraph(filePath)) continue; // Bỏ qua nếu không tồn tại file test

                // Thực thi 5 thuật toán trên cùng 1 bộ dữ liệu đồ thị
                double t1 = dijkstraArray();
                double t2 = dijkstraHeap();
                double t3 = bellmanFord();
                double t4 = floydWarshall();
                double t5 = nDijkstra();

                // Xuất 1 dòng dữ liệu ngăn cách bằng dấu phẩy theo chuẩn CSV
                csv << type << ", " << n << ", " << m << ", " << sample << ", "
                    << t1 << ", " << t2 << ", " << t3 << ", " << t4 << ", " << t5 << "\n";

                cout << "Da xong: " << filePath << endl;
            }
        }
    }

    csv.close(); // Đóng file để đảm bảo toàn bộ dữ liệu được ghi xuống ổ cứng
    cout << "===> HOAN THANH! KET QUA DA LUU VAO FILE results.csv <===" << endl;
    return 0;
}