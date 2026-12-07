#ifndef REFERENCE_H
#define REFERENCE_H

#include <stdint.h>
#include "config.h"


int reference_matrice_vecteur(
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t v[MAT_DIM],
    int64_t res[MAT_DIM]
);


int reference_vecteur_matrice(
    int64_t v[MAT_DIM],
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM]
);


int reference_matrice_matrice(
    int64_t M1[MAT_DIM][MAT_DIM],
    int64_t M2[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM][MAT_DIM]
);


#endif