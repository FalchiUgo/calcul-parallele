#include "utilitaires.h"

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>


/* ================================================== */
/*              GENERATION DES DONNEES                */
/* ================================================== */


/* Generation d'un entier aleatoire entre -100 et 100 */

int64_t random_int64(void)
{
    return (rand() % 201) - 100;
}


/* Generation d'un vecteur aleatoire */

void generer_vecteur(int64_t v[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        v[i] = random_int64();
    }
}


/* Generation d'une matrice aleatoire */

void generer_matrice(int64_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {
            M[i][j] = random_int64();
        }
    }
}


/* Generation d'une matrice identite */

void generer_identite(int64_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            if (i == j) {
                M[i][j] = 1;
            }
            else {
                M[i][j] = 0;
            }
        }
    }
}


/* ================================================== */
/*              AFFICHAGE DES DONNEES                 */
/* ================================================== */


/* Affichage d'un vecteur */

void imprimer_vecteur(int64_t v[MAT_DIM])
{
    printf("[ ");

    for (int i = 0; i < MAT_DIM; i++) {
        printf("%" PRId64 " ", v[i]);
    }

    printf("]\n");
}


/* Affichage d'une matrice */

void imprimer_matrice(int64_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        printf("| ");

        for (int j = 0; j < MAT_DIM; j++) {
            printf("%6" PRId64 " ", M[i][j]);
        }

        printf("|\n");
    }
}


/* ================================================== */
/*              COMPARAISON DES DONNEES               */
/* ================================================== */


/* Comparaison de deux vecteurs */
/* Retourne 1 s'ils sont identiques, 0 sinon */

int comparer_vecteurs(int64_t v1[MAT_DIM], int64_t v2[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        if (v1[i] != v2[i]) {
            return 0;
        }
    }

    return 1;
}


/* Comparaison de deux matrices */
/* Retourne 1 si elles sont identiques, 0 sinon */

int comparer_matrices(
    int64_t M1[MAT_DIM][MAT_DIM],
    int64_t M2[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            if (M1[i][j] != M2[i][j]) {
                return 0;
            }
        }
    }

    return 1;
}
