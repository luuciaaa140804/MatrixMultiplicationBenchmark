#include <vector>
#include <cstdlib>
using namespace std;

vector<vector<double>> createMatrix(int n) {
    vector<vector<double>> M(n, vector<double>(n));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            M[i][j] = (double) rand() / RAND_MAX;
    return M;
}

vector<vector<double>> multiplyMatrices(vector<vector<double>> &A, vector<vector<double>> &B) {
    int n = A.size();
    vector<vector<double>> C(n, vector<double>(n, 0));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            for(int k=0;k<n;k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}
