#include "algorithmes.h"


/* =========================================
   Produit matrice-vecteur naif
   ========================================= */

void produit_matrice_vecteur(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        res[i] = 0;

        for (int j = 0; j < MAT_DIM; j++) {

            res[i] += M[i][j] * v[j];
        }
    }
}


/* =========================================
   Produit vecteur-matrice naif
   ========================================= */

void produit_vecteur_matrice(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        res[i] = 0;

        for (int j = 0; j < MAT_DIM; j++) {

            res[i] += v[j] * M[j][i];
        }
    }
}


/* =========================================
   Produit matrice-matrice naif
   Ordre des boucles : i, j, k
   ========================================= */

void produit_matrice_matrice(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM][MAT_DIM])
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