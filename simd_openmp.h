#ifndef SIMD_OPENMP_H
#define SIMD_OPENMP_H

#include "config.h"

void mv_omp(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM]);

void vm_omp(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM]);

void mm_omp(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]);

#endif