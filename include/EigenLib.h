#pragma once

#ifdef _WIN32
  #ifdef EIGENLIB_EXPORTS
    #define EIGENLIB_API __declspec(dllexport)
  #else
    #define EIGENLIB_API __declspec(dllimport)
  #endif
#else
  #define EIGENLIB_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

EIGENLIB_API int multiply(const double* A, const double* B, int n, double* C);

EIGENLIB_API int powerMethod(const double* A, int n, int maxIter, double tol, double* outVec, int* outIter);

EIGENLIB_API int eigenvalue(const double* A, const double* v, int n, double* outLambda);

EIGENLIB_API int eigenvector(const double* v, int n, double* outVec);

EIGENLIB_API int residual(const double* A, const double* v, int n, double lambda, double* outResidual);

#ifdef __cplusplus
}
#endif