#ifndef UTILITAIRES_H
#define UTILITAIRES_H

#include <stdint.h>
#include "config.h"

/* GENERATION */

int64_t random_int64(void);

void generer_vecteur(int64_t v[MAT_DIM]);

void generer_matrice(int64_t M[MAT_DIM][MAT_DIM]);

void generer_identite(int64_t M[MAT_DIM][MAT_DIM]);

/* AFFICHAGE */

void imprimer_vecteur(int64_t v[MAT_DIM]);

void imprimer_matrice(int64_t M[MAT_DIM][MAT_DIM]);

/* COMPARAISON */

int comparer_vecteurs(int64_t v1[MAT_DIM], int64_t v2[MAT_DIM]);

int comparer_matrices(
    int64_t M1[MAT_DIM][MAT_DIM],
    int64_t M2[MAT_DIM][MAT_DIM]
);

#endif