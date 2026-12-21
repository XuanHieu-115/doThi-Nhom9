#include <iostream>
#include <vector>
#include <fstream>
#include <random>
#include <string>
#include <cstdlib> // Thư viện để dùng lệnh system()

using namespace std;

// Seed cố định để sinh dữ liệu có thể tái tạo lại được theo yêu cầu
mt19937 rng(123456789);
//mt19937 rng(time(0));//Khởi tạo bộ sinh số ngẫu nhiên với SEED ngẫu nhiên theo thời gian thực (time 0)
// Hàm sinh 1 đồ thị có hướng, có trọng số và ghi ra file
void generateGraph(int n, int m, const string& filename) {
    ofstream out(filename);
    // Kiểm tra mở file thành công trước khi ghi
    if (!out.is_open()) {
        cout << "Loi: Khong tao duoc file " << filename << endl;
        return;
    }
    out << n << " " << m << "\n"; // Dòng đầu: số đỉnh n, số cạnh m

    // Phân phối đều: trọng số [1, 100], đỉnh [1, n]
    uniform_int_distribution<int> weight_dist(1, 100);
    uniform_int_distribution<int> node_dist(1, n);

    for (int i = 0; i < m; ++i) {
        int u = node_dist(rng);
        int v = node_dist(rng);
        while (u == v) v = node_dist(rng); // Tránh khuyên (self-loop), lặp vô hạn nếu n = 1
        int w = weight_dist(rng);
        out << u << " " << v << " " << w << "\n";
    }
    out.close();
}

int main() {
    // Tự động tạo thư mục tests bằng lệnh hệ thống
    system("mkdir tests 2> nul");

    // 8 mức kích thước đỉnh (N) theo đúng tiêu chí đề bài
    vector<int> sizes = { 10, 50, 100, 150, 200, 300, 400, 500 };

    cout << "Dang sinh 80 file test..." << endl;

    for (int n : sizes) {
        for (int test_id = 1; test_id <= 5; ++test_id) {
            // 1. Đồ thị thưa: m = 3 * n
            int m_sparse = 3 * n;
            string sparse_file = "tests/sparse_n" + to_string(n) + "_" + to_string(test_id) + ".txt";
            generateGraph(n, m_sparse, sparse_file);

            // 2. Đồ thị dày: m = n * (n - 1) / 4
            int m_dense = (n * (n - 1)) / 4;
            string dense_file = "tests/dense_n" + to_string(n) + "_" + to_string(test_id) + ".txt";
            generateGraph(n, m_dense, dense_file);
        }
    }

    cout << "\n===> DA SINH THANH CONG 80 FILE TEST TRONG THU MUC tests/! <===" << endl;
    return 0;
}
