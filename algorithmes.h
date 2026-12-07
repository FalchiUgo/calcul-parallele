#ifndef ALGORITHMES_H
#define ALGORITHMES_H

#include <stdint.h>
#include "config.h"

/* Produit matrice-vecteur */
void produit_matrice_vecteur(
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t v[MAT_DIM],
    int64_t res[MAT_DIM]
);

/* Produit vecteur-matrice */
void produit_vecteur_matrice(
    int64_t v[MAT_DIM],
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM]
);

/* Produit matrice-matrice */
void produit_matrice_matrice(
    int64_t M1[MAT_DIM][MAT_DIM],
    int64_t M2[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM][MAT_DIM]
);

#endif