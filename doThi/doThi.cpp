#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <fstream>
using namespace std;

const long long INF = 1e18; // Giá trị tượng trưng cho vô cùng (không có đường đi)

// Cấu trúc lưu cạnh đồ thị
struct Edge {
    int u, v;       // Cạnh u -> v
    long long w;    // Trọng số
};

// ============================================================================
// 1. DIJKSTRA DÙNG MẢNG: O(n^2) - Tìm đường đi ngắn nhất từ 1 nguồn
// ============================================================================
vector<long long> dijkstraArray(int n, int start, const vector<vector<pair<int, long long>>>& adj) {
    vector<long long> dist(n + 1, INF);
    vector<bool> visited(n + 1, false);

    dist[start] = 0;

    for (int step = 1; step <= n; ++step) {
        int u = -1;
        // Quét mảng tìm đỉnh chưa thăm có khoảng cách nhỏ nhất
        for (int i = 1; i <= n; ++i) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            long long w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
    return dist;
}

// ============================================================================
// 2. DIJKSTRA DÙNG HEAP: O((n + m) log n) - Tìm đường đi ngắn nhất từ 1 nguồn
// ============================================================================
vector<long long> dijkstraHeap(int n, int start, const vector<vector<pair<int, long long>>>& adj) {
    vector<long long> dist(n + 1, INF);
    // Min-heap lưu cặp {khoảng cách, đỉnh}
    priority_queue<pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>> pq;

    dist[start] = 0;
    pq.push({ 0, start });

    while (!pq.empty()) {
        auto topNode = pq.top();
        long long d = topNode.first;
        int u = topNode.second;
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            long long w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({ dist[v], v });
            }
        }
    }
    return dist;
}

// ============================================================================
// 3. BELLMAN-FORD: O(n * m) - Có kiểm tra chu trình âm
// ============================================================================
bool bellmanFord(int n, int start, const vector<Edge>& edges, vector<long long>& dist) {
    dist.assign(n + 1, INF);
    dist[start] = 0;

    // Lặp n - 1 bước để cập nhật khoảng cách
    for (int i = 1; i <= n - 1; ++i) {
        bool changed = false;
        for (const auto& e : edges) {
            if (dist[e.u] < INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
            }
        }
        if (!changed) break; // Dừng sớm nếu không còn khoảng cách nào được tối ưu
    }

    // Bước kiểm tra chu trình âm: nếu vẫn còn cạnh rút ngắn được
    for (const auto& e : edges) {
        if (dist[e.u] < INF && dist[e.u] + e.w < dist[e.v]) {
            return false; // Phát hiện có chu trình âm
        }
    }
    return true; // Không có chu trình âm
}

// ============================================================================
// 4. CHẠY N LẦN DIJKSTRA: Mọi cặp đỉnh
// ============================================================================
vector<vector<long long>> allPairsDijkstra(int n, const vector<vector<pair<int, long long>>>& adj) {
    vector<vector<long long>> allDist(n + 1);
    for (int i = 1; i <= n; ++i) {
        allDist[i] = dijkstraHeap(n, i, adj);
    }
    return allDist;
}

// ============================================================================
// 5. FLOYD-WARSHALL: O(n^3) - Mọi cặp đỉnh
// ============================================================================
void floydWarshall(int n, vector<vector<long long>>& dist) {
    // k là đỉnh trung gian (bắt buộc vòng lặp k phải nằm ngoài cùng)
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (dist[i][k] < INF && dist[k][j] < INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
}

// ============================================================================
// HÀM MAIN: Chạy mẫu và in kết quả đầy đủ cả 5 phần
// ============================================================================
int main() {
    //int n = 4; // Số đỉnh: 1, 2, 3, 4
    //1. mở file test
    string ten_file = "test.txt";
    ifstream fin(ten_file);

    if (!fin.is_open()) {
        cout << "Loi: Khong mo duoc file '" << ten_file << "'! Hay kiem tra lai duong dan.\n";
        return 1;
    }

    // 2. Đọc số đỉnh n và số cạnh m từ dòng đầu tiên của file
    int n, m;
    fin >> n >> m;
    // Cấu trúc dữ liệu cho Dijkstra (danh sách kề)
    vector<vector<pair<int, long long>>> adj(n + 1);

    // Cấu trúc dữ liệu cho Bellman-Ford (danh sách cạnh)
    vector<Edge> edges;

    // Cấu trúc dữ liệu cho Floyd-Warshall (ma trận khoảng cách)
    vector<vector<long long>> distFloyd(n + 1, vector<long long>(n + 1, INF));
    for (int i = 1; i <= n; ++i) distFloyd[i][i] = 0;

    // Hàm thêm cạnh có hướng
    auto addEdge = [&](int u, int v, long long w) {
        adj[u].push_back({ v, w });
        edges.push_back({ u, v, w });
        distFloyd[u][v] = min(distFloyd[u][v], w);
    };
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        fin >> u >> v >> w;
        addEdge(u, v, w);
    }
    fin.close();
    //// Đồ thị thử nghiệm:
    //// 1 -> 2 (2)
    //// 1 -> 3 (5)
    //// 2 -> 3 (1)
    //// 3 -> 4 (3)
    //addEdge(1, 2, 2);
    //addEdge(1, 3, 5);
    //addEdge(2, 3, 1);
    //addEdge(3, 4, 3);

    cout << "========================================================\n";
    cout << "1. DIJKSTRA MANG O(n^2) - Tu nguon 1:\n";
    vector<long long> dArray = dijkstraArray(n, 1, adj);
    for (int i = 1; i <= n; ++i) {
        cout << "1 -> " << i << " : " << (dArray[i] == INF ? -1 : dArray[i]) << "\n";
    }

    cout << "\n========================================================\n";
    cout << "2. DIJKSTRA HEAP O((n + m) log n) - Tu nguon 1:\n";
    vector<long long> dHeap = dijkstraHeap(n, 1, adj);
    for (int i = 1; i <= n; ++i) {
        cout << "1 -> " << i << " : " << (dHeap[i] == INF ? -1 : dHeap[i]) << "\n";
    }

    cout << "\n========================================================\n";
    cout << "3. BELLMAN-FORD O(nm) - Tu nguon 1:\n";
    vector<long long> dBF;
    if (bellmanFord(n, 1, edges, dBF)) {
        cout << "Khong co chu trinh am. Khoang cach:\n";
        for (int i = 1; i <= n; ++i) {
            cout << "1 -> " << i << " : " << (dBF[i] == INF ? -1 : dBF[i]) << "\n";
        }
    }
    else {
        cout << "Canh bao: Do thi chua chu trinh am!\n";
    }

    cout << "\n========================================================\n";
    cout << "4. N LAN DIJKSTRA (MOI CAP DINH):\n";
    vector<vector<long long>> allDijk = allPairsDijkstra(n, adj);
    cout << "Dinh\t";
    for (int i = 1; i <= n; ++i) cout << i << "\t";
    cout << "\n";
    for (int i = 1; i <= n; ++i) {
        cout << i << "\t";
        for (int j = 1; j <= n; ++j) {
            if (allDijk[i][j] == INF) cout << "INF\t";
            else cout << allDijk[i][j] << "\t";
        }
        cout << "\n";
    }

    cout << "\n========================================================\n";
    cout << "5. FLOYD-WARSHALL O(n^3) (MOI CAP DINH):\n";
    floydWarshall(n, distFloyd);
    cout << "Dinh\t";
    for (int i = 1; i <= n; ++i) cout << i << "\t";
    cout << "\n";
    for (int i = 1; i <= n; ++i) {
        cout << i << "\t";
        for (int j = 1; j <= n; ++j) {
            if (distFloyd[i][j] == INF) cout << "INF\t";
            else cout << distFloyd[i][j] << "\t";
        }
        cout << "\n";
    }
    cout << "========================================================\n";

    return 0;
}