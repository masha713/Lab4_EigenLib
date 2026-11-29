#include "EigenLib.h"
#include <cmath>
#include <vector>

namespace {

double norm2(const double* v, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        sum += v[i] * v[i];
    }
    return std::sqrt(sum);
}

bool matVecMul(const double* A, const double* x, int n, double* y) {
    for (int i = 0; i < n; ++i) {
        double acc = 0.0;
        const int rowOffset = i * n;
        for (int j = 0; j < n; ++j) {
            acc += A[rowOffset + j] * x[j];
        }
        y[i] = acc;
    }
    return true;
}

} // namespace

int multiply(const double* A, const double* B, int n, double* C) {
    if (!A || !B || !C || n <= 0) {
        return -1;
    }

    for (int i = 0; i < n; ++i) {
        const int rowOffset = i * n;
        for (int j = 0; j < n; ++j) {
            double sum = 0.0;
            for (int k = 0; k < n; ++k) {
                sum += A[rowOffset + k] * B[k * n + j];
            }
            C[rowOffset + j] = sum;
        }
    }

    return 0;
}

int powerMethod(const double* A, int n, int maxIter, double tol, double* outVec, int* outIter) {
    if (!A || !outVec || n <= 0 || maxIter <= 0 || tol < 0.0) {
        return -1;
    }

    std::vector<double> x(static_cast<std::size_t>(n), 1.0);
    double n0 = norm2(x.data(), n);
    if (n0 == 0.0) {
        return -2;
    }
    for (int i = 0; i < n; ++i) {
        x[i] /= n0;
    }

    std::vector<double> y(static_cast<std::size_t>(n), 0.0);
    int iterUsed = 0;
    bool converged = false;

    for (int iter = 1; iter <= maxIter; ++iter) {
        iterUsed = iter;
        matVecMul(A, x.data(), n, y.data());

        double ny = norm2(y.data(), n);
        if (ny == 0.0 || !std::isfinite(ny)) {
            return -2;
        }

        for (int i = 0; i < n; ++i) {
            y[i] /= ny;
        }

        double diff = 0.0;
        for (int i = 0; i < n; ++i) {
            double d = y[i] - x[i];
            diff += d * d;
        }
        diff = std::sqrt(diff);

        x = y;

        if (diff <= tol) {
            converged = true;
            break;
        }
    }

    for (int i = 0; i < n; ++i) {
        outVec[i] = x[i];
    }
    if (outIter) {
        *outIter = iterUsed;
    }

    return converged ? 0 : -2;
}

int eigenvalue(const double* A, const double* v, int n, double* outLambda) {
    if (!A || !v || !outLambda || n <= 0) {
        return -1;
    }

    double denom = 0.0;
    for (int i = 0; i < n; ++i) {
        denom += v[i] * v[i];
    }
    if (denom == 0.0) {
        return -2;
    }

    std::vector<double> Av(static_cast<std::size_t>(n), 0.0);
    matVecMul(A, v, n, Av.data());

    double num = 0.0;
    for (int i = 0; i < n; ++i) {
        num += v[i] * Av[i];
    }

    *outLambda = num / denom;
    return 0;
}

int eigenvector(const double* v, int n, double* outVec) {
    if (!v || !outVec || n <= 0) {
        return -1;
    }

    double nrm = norm2(v, n);
    if (nrm == 0.0 || !std::isfinite(nrm)) {
        return -2;
    }

    for (int i = 0; i < n; ++i) {
        outVec[i] = v[i] / nrm;
    }

    return 0;
}

int residual(const double* A, const double* v, int n, double lambda, double* outResidual) {
    if (!A || !v || !outResidual || n <= 0) {
        return -1;
    }

    std::vector<double> Av(static_cast<std::size_t>(n), 0.0);
    matVecMul(A, v, n, Av.data());

    double sumSq = 0.0;
    for (int i = 0; i < n; ++i) {
        double r = Av[i] - lambda * v[i];
        sumSq += r * r;
    }

    *outResidual = std::sqrt(sumSq);
    return 0;
}