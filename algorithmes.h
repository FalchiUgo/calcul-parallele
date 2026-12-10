#ifndef ALGORITHMES_H
#define ALGORITHMES_H

#include "config.h"

/* =========================================
   Algorithmes naifs
   ========================================= */

void produit_matrice_vecteur(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM]
);

void produit_vecteur_matrice(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM]
);

void produit_matrice_matrice(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);


/* =========================================
   Matrice-vecteur
   ========================================= */

void mv_ji(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM]
);

void mv_accumulateur(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM]
);


/* =========================================
   Vecteur-matrice
   ========================================= */

void vm_ji(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM]
);

void vm_accumulateur(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM]
);

void vm_transposee(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM]
);


/* =========================================
   Matrice-matrice
   ========================================= */

void mm_ikj(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);

void mm_jik(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);

void mm_jki(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);

void mm_kij(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);

void mm_kji(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);

void mm_accumulateur(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);

void mm_transposee(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM]
);

#endif