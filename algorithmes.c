#include "algorithmes.h"

/* Produit matrice-vecteur */
void produit_matrice_vecteur(
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t v[MAT_DIM],
    int64_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        res[i] = 0;

        for (int j = 0; j < MAT_DIM; j++) {
            res[i] += M[i][j] * v[j];
        }
    }
}

/* Produit vecteur-matrice */
void produit_vecteur_matrice(
    int64_t v[MAT_DIM],
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        res[i] = 0;

        for (int j = 0; j < MAT_DIM; j++) {
            res[i] += v[j] * M[j][i];
        }
    }
}

/* Produit matrice-matrice */
void produit_matrice_matrice(
    int64_t M1[MAT_DIM][MAT_DIM],
    int64_t M2[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            res[i][j] = 0;

            for (int k = 0; k < MAT_DIM; k++) {
                res[i][j] += M1[i][k] * M2[k][j];
            }
        }
    }
}