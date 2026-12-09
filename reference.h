#ifndef REFERENCE_H
#define REFERENCE_H

#include "config.h"

int reference_matrice_vecteur(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM]
);

int reference_vecteur_matrice(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM]
);

int reference_matrice_matrice(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM][MAT_DIM]
);

#endif