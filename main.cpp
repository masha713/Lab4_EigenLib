#include <windows.h>
#include <iomanip>
#include <iostream>
#include <vector>

using MaGetVersionFn = int (*)();
using MaErrorStringFn = const char* (*)(int);
using MaDeterminantFn = int (*)(const double*, int, double*);
using MaInverseFn = int (*)(const double*, int, double*);
using MaRankFn = int (*)(const double*, int, int, double, int*);
using MaIsSingularFn = int (*)(const double*, int, double, int*);

int main() {
    HMODULE hDll = LoadLibraryA("MatrixAnalysis.dll");
    if (!hDll) {
        std::cerr << "Failed to load MatrixAnalysis.dll\n";
        return 1;
    }

    auto ma_getVersion = reinterpret_cast<MaGetVersionFn>(GetProcAddress(hDll, "ma_getVersion"));
    auto ma_errorString = reinterpret_cast<MaErrorStringFn>(GetProcAddress(hDll, "ma_errorString"));
    auto ma_determinant = reinterpret_cast<MaDeterminantFn>(GetProcAddress(hDll, "ma_determinant"));
    auto ma_inverse = reinterpret_cast<MaInverseFn>(GetProcAddress(hDll, "ma_inverse"));
    auto ma_rank = reinterpret_cast<MaRankFn>(GetProcAddress(hDll, "ma_rank"));
    auto ma_isSingular = reinterpret_cast<MaIsSingularFn>(GetProcAddress(hDll, "ma_isSingular"));

    if (!ma_getVersion || !ma_errorString || !ma_determinant || !ma_inverse || !ma_rank || !ma_isSingular) {
        std::cerr << "Failed to resolve one or more functions\n";
        FreeLibrary(hDll);
        return 1;
    }

    std::cout << "Explicit Version: " << ma_getVersion() << "\n";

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

    FreeLibrary(hDll);
    return 0;
}