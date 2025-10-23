#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <random>

using namespace std;

vector<vector<double>> create_matrix(int n) {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0.0, 1.0);

    vector<vector<double>> mat(n, vector<double>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            mat[i][j] = dis(gen);
    return mat;
}

vector<vector<double>> multiply_matrices(const vector<vector<double>> &A, const vector<vector<double>> &B) {
    int n = A.size();
    vector<vector<double>> C(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < n; ++k)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

int main() {
    vector<int> sizes = {256, 512, 1024};
    ofstream csv("C:\\Users\\lucia\\Individual_Assignment1\\results\\cpp_times.csv");
    csv << "size,run,time_seconds\n";

    for (int n : sizes) {
        for (int r = 1; r <= 3; ++r) {
            auto A = create_matrix(n);
            auto B = create_matrix(n);

            auto start = chrono::high_resolution_clock::now();
            auto C = multiply_matrices(A, B);
            auto end = chrono::high_resolution_clock::now();

            chrono::duration<double> diff = end - start;
            csv << n << "," << r << "," << diff.count() << "\n";
            cout << "C++ - n=" << n << " run=" << r << " time=" << diff.count() << "s\n";
        }
    }

    csv.close();
    cout << "✅ Benchmark C++ is finished. Results are kept in results\\cpp_times.csv\n";
    return 0;
}

