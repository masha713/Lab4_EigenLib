#include "MatrixAnalysis.h"
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::cout << "Version: " << ma_getVersion() << "\n";

    const int n = 2;
    std::vector<double> m = {1.0, 2.0, 3.0, 4.0};

    double det = 0.0;
    int stDet = ma_determinant(m.data(), n, &det);
    std::cout << "det status: " << stDet << " (" << ma_errorString(stDet) << "), det = " << det << "\n";

    int rank = 0;
    int stRank = ma_rank(m.data(), n, n, 0.0, &rank);
    std::cout << "rank status: " << stRank << ", rank = " << rank << "\n";

    int sing = 0;
    int stSing = ma_isSingular(m.data(), n, 0.0, &sing);
    std::cout << "singular status: " << stSing << ", isSingular = " << sing << "\n";

    std::vector<double> inv(static_cast<std::size_t>(n * n), 0.0);
    int stInv = ma_inverse(m.data(), n, inv.data());
    std::cout << "inverse status: " << stInv << "\n";
    if (stInv == 0) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                std::cout << std::setw(8) << inv[static_cast<std::size_t>(i * n + j)] << " ";
            }
            std::cout << "\n";
        }
    }

    int stErr = ma_determinant(nullptr, n, &det);
    std::cout << "nullptr status: " << stErr << " (" << ma_errorString(stErr) << ")\n";

    // Граничний випадок: вироджена матриця (det == 0)
    std::vector<double> singMat = {1.0, 2.0, 2.0, 4.0};
    double detSing = 0.0;
    int stDetSing = ma_determinant(singMat.data(), 2, &detSing);
    std::cout << "singular det status: " << stDetSing << " (" << ma_errorString(stDetSing)
              << "), det = " << detSing << "\n";

    std::vector<double> invSing(4, 0.0);
    int stInvSing = ma_inverse(singMat.data(), 2, invSing.data());
    std::cout << "singular inverse status: " << stInvSing << " (" << ma_errorString(stInvSing) << ")\n";

    // Граничний випадок: некоректна розмірність (n = 0)
    double detZero = 0.0;
    int stZeroN = ma_determinant(m.data(), 0, &detZero);
    std::cout << "n=0 status: " << stZeroN << " (" << ma_errorString(stZeroN) << ")\n";

    return 0;
}