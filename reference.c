#include <flint/fmpz.h>
#include <flint/fmpz_mat.h>

#include "reference.h"


/* Verification de la taille des entiers FLINT */

#if FLINT_BITS != 64
#error "Ce module necessite une version 64 bits de FLINT"
#endif


/* ================================================== */
/*               CONVERSIONS VERS FLINT               */
/* ================================================== */


static void matrice_vers_flint(
    int64_t M[MAT_DIM][MAT_DIM],
    fmpz_mat_t F)
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            fmpz_set_si(
                fmpz_mat_entry(F, i, j),
                M[i][j]
            );
        }
    }
}


static void colonne_vers_flint(
    int64_t v[MAT_DIM],
    fmpz_mat_t F)
{
    for (int i = 0; i < MAT_DIM; i++) {

        fmpz_set_si(
            fmpz_mat_entry(F, i, 0),
            v[i]
        );
    }
}


static void ligne_vers_flint(
    int64_t v[MAT_DIM],
    fmpz_mat_t F)
{
    for (int i = 0; i < MAT_DIM; i++) {

        fmpz_set_si(
            fmpz_mat_entry(F, 0, i),
            v[i]
        );
    }
}


/* ================================================== */
/*               CONVERSIONS DEPUIS FLINT             */
/* ================================================== */


static int flint_vers_matrice(
    fmpz_mat_t F,
    int64_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j++) {

            if (!fmpz_fits_si(fmpz_mat_entry(F, i, j))) {
                return 0;
            }

            M[i][j] = fmpz_get_si(
                fmpz_mat_entry(F, i, j)
            );
        }
    }

    return 1;
}


static int flint_vers_colonne(
    fmpz_mat_t F,
    int64_t v[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        if (!fmpz_fits_si(fmpz_mat_entry(F, i, 0))) {
            return 0;
        }

        v[i] = fmpz_get_si(
            fmpz_mat_entry(F, i, 0)
        );
    }

    return 1;
}


static int flint_vers_ligne(
    fmpz_mat_t F,
    int64_t v[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        if (!fmpz_fits_si(fmpz_mat_entry(F, 0, i))) {
            return 0;
        }

        v[i] = fmpz_get_si(
            fmpz_mat_entry(F, 0, i)
        );
    }

    return 1;
}


/* ================================================== */
/*               PRODUIT MATRICE-VECTEUR               */
/* ================================================== */


int reference_matrice_vecteur(
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t v[MAT_DIM],
    int64_t res[MAT_DIM])
{
    fmpz_mat_t A, V, R;

    /* Initialisation */

    fmpz_mat_init(A, MAT_DIM, MAT_DIM);
    fmpz_mat_init(V, MAT_DIM, 1);
    fmpz_mat_init(R, MAT_DIM, 1);

    /* Conversion des donnees */

    matrice_vers_flint(M, A);
    colonne_vers_flint(v, V);

    /* Calcul */

    fmpz_mat_mul(R, A, V);

    /* Recuperation du resultat */

    int succes = flint_vers_colonne(R, res);

    /* Liberation de la memoire */

    fmpz_mat_clear(A);
    fmpz_mat_clear(V);
    fmpz_mat_clear(R);

    return succes;
}


/* ================================================== */
/*               PRODUIT VECTEUR-MATRICE               */
/* ================================================== */


int reference_vecteur_matrice(
    int64_t v[MAT_DIM],
    int64_t M[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM])
{
    fmpz_mat_t V, A, R;

    /* Initialisation */

    fmpz_mat_init(V, 1, MAT_DIM);
    fmpz_mat_init(A, MAT_DIM, MAT_DIM);
    fmpz_mat_init(R, 1, MAT_DIM);

    /* Conversion des donnees */

    ligne_vers_flint(v, V);
    matrice_vers_flint(M, A);

    /* Calcul */

    fmpz_mat_mul(R, V, A);

    /* Recuperation du resultat */

    int succes = flint_vers_ligne(R, res);

    /* Liberation de la memoire */

    fmpz_mat_clear(V);
    fmpz_mat_clear(A);
    fmpz_mat_clear(R);

    return succes;
}


/* ================================================== */
/*               PRODUIT MATRICE-MATRICE               */
/* ================================================== */


int reference_matrice_matrice(
    int64_t M1[MAT_DIM][MAT_DIM],
    int64_t M2[MAT_DIM][MAT_DIM],
    int64_t res[MAT_DIM][MAT_DIM])
{
    fmpz_mat_t A, B, C;

    /* Initialisation */

    fmpz_mat_init(A, MAT_DIM, MAT_DIM);
    fmpz_mat_init(B, MAT_DIM, MAT_DIM);
    fmpz_mat_init(C, MAT_DIM, MAT_DIM);

    /* Conversion des donnees */

    matrice_vers_flint(M1, A);
    matrice_vers_flint(M2, B);

    /* Calcul */

    fmpz_mat_mul(C, A, B);

    /* Recuperation du resultat */

    int succes = flint_vers_matrice(C, res);

    /* Liberation de la memoire */

    fmpz_mat_clear(A);
    fmpz_mat_clear(B);
    fmpz_mat_clear(C);

    return succes;
}