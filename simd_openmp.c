#include "simd_openmp.h"

/* =========================================================
   1. PRODUIT MATRICE-VECTEUR OPENMP SIMD
   ========================================================= */

void mv_omp(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        scalaire_t somme = 0;

        #pragma omp simd reduction(+:somme)
        for (int j = 0; j < MAT_DIM; j++) {

            somme += M[i][j] * v[j];

        }

        res[i] = somme;
    }
}


/* =========================================================
   2. PRODUIT VECTEUR-MATRICE OPENMP SIMD
   ========================================================= */

void vm_omp(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    #pragma omp simd
    for (int i = 0; i < MAT_DIM; i++) {
        res[i] = 0;
    }

    for (int j = 0; j < MAT_DIM; j++) {

        scalaire_t a = v[j];

        #pragma omp simd
        for (int i = 0; i < MAT_DIM; i++) {

            res[i] += a * M[j][i];

        }
    }
}


/* =========================================================
   3. PRODUIT MATRICE-MATRICE OPENMP SIMD IKJ
   ========================================================= */

void mm_omp(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        #pragma omp simd
        for (int j = 0; j < MAT_DIM; j++) {
            C[i][j] = 0;
        }
    }

    for (int i = 0; i < MAT_DIM; i++) {
        for (int k = 0; k < MAT_DIM; k++) {

            scalaire_t a = A[i][k];

            #pragma omp simd
            for (int j = 0; j < MAT_DIM; j++) {

                C[i][j] += a * B[k][j];

            }
        }
    }
}