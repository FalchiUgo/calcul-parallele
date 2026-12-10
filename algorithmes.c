#include <stdlib.h>

#include "algorithmes.h"


/* =========================================
   1. FONCTIONS INTERNES
   ========================================= */

static void initialiser_vecteur(
    scalaire_t v[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        v[i] = 0;
    }
}


static void initialiser_matrice(
    scalaire_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {
            M[i][j] = 0;
        }
    }
}


static void transposer(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t T[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {
            T[j][i] = M[i][j];
        }
    }
}


/* =========================================
   2. ALGORITHMES NAIFS
   ========================================= */


/* Matrice-vecteur : IJ */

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


/* Vecteur-matrice : IJ */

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


/* Matrice-matrice : IJK */

void produit_matrice_matrice(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            C[i][j] = 0;

            for (int k = 0; k < MAT_DIM; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


/* =========================================
   3. PERMUTATIONS DES BOUCLES
   ========================================= */


/* Matrice-vecteur : JI */

void mv_ji(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    initialiser_vecteur(res);

    for (int j = 0; j < MAT_DIM; j++) {
        for (int i = 0; i < MAT_DIM; i++) {
            res[i] += M[i][j] * v[j];
        }
    }
}


/* Vecteur-matrice : JI */

void vm_ji(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    initialiser_vecteur(res);

    for (int j = 0; j < MAT_DIM; j++) {
        for (int i = 0; i < MAT_DIM; i++) {
            res[i] += v[j] * M[j][i];
        }
    }
}


/* Matrice-matrice : IKJ */

void mm_ikj(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    initialiser_matrice(C);

    for (int i = 0; i < MAT_DIM; i++) {
        for (int k = 0; k < MAT_DIM; k++) {
            for (int j = 0; j < MAT_DIM; j++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


/* Matrice-matrice : JIK */

void mm_jik(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    for (int j = 0; j < MAT_DIM; j++) {
        for (int i = 0; i < MAT_DIM; i++) {

            C[i][j] = 0;

            for (int k = 0; k < MAT_DIM; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


/* Matrice-matrice : JKI */

void mm_jki(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    initialiser_matrice(C);

    for (int j = 0; j < MAT_DIM; j++) {
        for (int k = 0; k < MAT_DIM; k++) {
            for (int i = 0; i < MAT_DIM; i++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


/* Matrice-matrice : KIJ */

void mm_kij(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    initialiser_matrice(C);

    for (int k = 0; k < MAT_DIM; k++) {
        for (int i = 0; i < MAT_DIM; i++) {
            for (int j = 0; j < MAT_DIM; j++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


/* Matrice-matrice : KJI */

void mm_kji(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    initialiser_matrice(C);

    for (int k = 0; k < MAT_DIM; k++) {
        for (int j = 0; j < MAT_DIM; j++) {
            for (int i = 0; i < MAT_DIM; i++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


/* =========================================
   4. ACCUMULATEURS LOCAUX
   ========================================= */


/* Matrice-vecteur */

void mv_accumulateur(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        scalaire_t somme = 0;

        for (int j = 0; j < MAT_DIM; j++) {
            somme += M[i][j] * v[j];
        }

        res[i] = somme;
    }
}


/* Vecteur-matrice */

void vm_accumulateur(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        scalaire_t somme = 0;

        for (int j = 0; j < MAT_DIM; j++) {
            somme += v[j] * M[j][i];
        }

        res[i] = somme;
    }
}


/* Matrice-matrice */

void mm_accumulateur(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            scalaire_t somme = 0;

            for (int k = 0; k < MAT_DIM; k++) {
                somme += A[i][k] * B[k][j];
            }

            C[i][j] = somme;
        }
    }
}


/* =========================================
   5. TRANSPOSITION
   ========================================= */


/* Vecteur-matrice avec matrice transposee */

void vm_transposee(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    scalaire_t (*T)[MAT_DIM] =
        malloc(sizeof(scalaire_t[MAT_DIM][MAT_DIM]));

    if (T == NULL) {
        abort();
    }

    transposer(M, T);

    for (int i = 0; i < MAT_DIM; i++) {

        scalaire_t somme = 0;

        for (int j = 0; j < MAT_DIM; j++) {
            somme += v[j] * T[i][j];
        }

        res[i] = somme;
    }

    free(T);
}


/* Matrice-matrice avec B transposee */

void mm_transposee(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    scalaire_t (*T)[MAT_DIM] =
        malloc(sizeof(scalaire_t[MAT_DIM][MAT_DIM]));

    if (T == NULL) {
        abort();
    }

    transposer(B, T);

    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            scalaire_t somme = 0;

            for (int k = 0; k < MAT_DIM; k++) {
                somme += A[i][k] * T[j][k];
            }

            C[i][j] = somme;
        }
    }

    free(T);
}

