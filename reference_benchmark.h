#ifndef REFERENCE_BENCHMARK_H
#define REFERENCE_BENCHMARK_H

#include "config.h"

const char *nom_mode_reference(void);

int reference_bench_mv(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM]
);

int reference_bench_vm(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM]
);

int reference_bench_mm(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM][MAT_DIM]
);

#endif