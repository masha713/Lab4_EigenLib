#include "EigenLib.h"
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const int n = 3;
    std::vector<double> A = {
        4.0, 1.0, 0.0,
        1.0, 3.0, 1.0,
        0.0, 1.0, 2.0
    };
    std::vector<double> B = {
        1.0, 2.0, 0.0,
        0.0, 1.0, 3.0,
        2.0, 0.0, 1.0
    };
    std::vector<double> C(static_cast<std::size_t>(n * n), 0.0);

    int rcMul = multiply(A.data(), B.data(), n, C.data());
    std::cout << "multiply rc = " << rcMul << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << std::setw(8) << C[static_cast<std::size_t>(i * n + j)] << " ";
        }
        std::cout << "\n";
    }

    std::vector<double> vec(static_cast<std::size_t>(n), 0.0);
    int iters = 0;
    int rcPow = powerMethod(A.data(), n, 1000, 1e-12, vec.data(), &iters);
    std::cout << "powerMethod rc = " << rcPow << ", iters = " << iters << "\n";

    std::vector<double> normVec(static_cast<std::size_t>(n), 0.0);
    int rcVec = eigenvector(vec.data(), n, normVec.data());
    std::cout << "eigenvector rc = " << rcVec << ": ";
    for (double val : normVec) {
        std::cout << std::setprecision(6) << val << " ";
    }
    std::cout << "\n";

    double lambda = 0.0;
    int rcEig = eigenvalue(A.data(), normVec.data(), n, &lambda);
    std::cout << "eigenvalue rc = " << rcEig << ", lambda = " << lambda << "\n";

    double res = 0.0;
    int rcRes = residual(A.data(), normVec.data(), n, lambda, &res);
    std::cout << "residual rc = " << rcRes << ", residual = " << res << "\n";

    int rcErr = multiply(nullptr, B.data(), n, C.data());
    std::cout << "nullptr test rc = " << rcErr << "\n";

    return 0;
}