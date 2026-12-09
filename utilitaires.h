#ifndef UTILITAIRES_H
#define UTILITAIRES_H

#include "config.h"

scalaire_t random_scalaire(void);

void generer_vecteur(
    scalaire_t v[MAT_DIM]
);

void generer_matrice(
    scalaire_t M[MAT_DIM][MAT_DIM]
);

void generer_identite(
    scalaire_t M[MAT_DIM][MAT_DIM]
);

void imprimer_vecteur(
    scalaire_t v[MAT_DIM]
);

void imprimer_matrice(
    scalaire_t M[MAT_DIM][MAT_DIM]
);

int comparer_scalaires(
    scalaire_t a,
    scalaire_t b
);

int comparer_vecteurs(
    scalaire_t v1[MAT_DIM],
    scalaire_t v2[MAT_DIM]
);

int comparer_matrices(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM]
);

#endif