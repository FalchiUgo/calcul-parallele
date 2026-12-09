#include "reference.h"


/* =========================================
   REFERENCE POUR LES ENTIERS : FLINT
   ========================================= */

#if SCALAR_TYPE == TYPE_INT64 || SCALAR_TYPE == TYPE_UINT64

#include <flint/fmpz.h>
#include <flint/fmpz_mat.h>

#if FLINT_BITS != 64
#error "Une version 64 bits de FLINT est necessaire"
#endif


/* Conversion d'un scalaire vers FLINT */

static void scalaire_vers_flint(
    fmpz_t destination,
    scalaire_t valeur)
{
#if SCALAR_TYPE == TYPE_INT64

    fmpz_set_si(destination, valeur);

#else

    fmpz_set_ui(destination, valeur);

#endif
}


/* Conversion de FLINT vers un scalaire */

static int flint_vers_scalaire(
    const fmpz_t source,
    scalaire_t *destination)
{
#if SCALAR_TYPE == TYPE_INT64

    if (!fmpz_fits_si(source)) {

        return 0;
    }

    *destination = fmpz_get_si(source);

#else

    if (fmpz_sgn(source) < 0 ||
        !fmpz_abs_fits_ui(source)) {

        return 0;
    }

    *destination = fmpz_get_ui(source);

#endif

    return 1;
}


/* Conversion d'une matrice */

static void matrice_vers_flint(
    scalaire_t M[MAT_DIM][MAT_DIM],
    fmpz_mat_t F)
{
    for (int i = 0; i < MAT_DIM; i++) {

        for (int j = 0; j < MAT_DIM; j++) {

            scalaire_vers_flint(
                fmpz_mat_entry(F, i, j),
                M[i][j]);
        }
    }
}


/* Conversion d'un vecteur colonne */

static void colonne_vers_flint(
    scalaire_t v[MAT_DIM],
    fmpz_mat_t F)
{
    for (int i = 0; i < MAT_DIM; i++) {

        scalaire_vers_flint(
            fmpz_mat_entry(F, i, 0),
            v[i]);
    }
}


/* Conversion d'un vecteur ligne */

static void ligne_vers_flint(
    scalaire_t v[MAT_DIM],
    fmpz_mat_t F)
{
    for (int i = 0; i < MAT_DIM; i++) {

        scalaire_vers_flint(
            fmpz_mat_entry(F, 0, i),
            v[i]);
    }
}


static int flint_vers_matrice(
    fmpz_mat_t F,
    scalaire_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        for (int j = 0; j < MAT_DIM; j++) {

            if (!flint_vers_scalaire(
                    fmpz_mat_entry(F, i, j),
                    &M[i][j])) {

                return 0;
            }
        }
    }

    return 1;
}


static int flint_vers_colonne(
    fmpz_mat_t F,
    scalaire_t v[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        if (!flint_vers_scalaire(
                fmpz_mat_entry(F, i, 0),
                &v[i])) {

            return 0;
        }
    }

    return 1;
}


static int flint_vers_ligne(
    fmpz_mat_t F,
    scalaire_t v[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        if (!flint_vers_scalaire(
                fmpz_mat_entry(F, 0, i),
                &v[i])) {

            return 0;
        }
    }

    return 1;
}


/* Produit matrice-vecteur */

int reference_matrice_vecteur(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    fmpz_mat_t A, V, R;

    fmpz_mat_init(A, MAT_DIM, MAT_DIM);
    fmpz_mat_init(V, MAT_DIM, 1);
    fmpz_mat_init(R, MAT_DIM, 1);

    matrice_vers_flint(M, A);
    colonne_vers_flint(v, V);

    fmpz_mat_mul(R, A, V);

    int succes = flint_vers_colonne(R, res);

    fmpz_mat_clear(A);
    fmpz_mat_clear(V);
    fmpz_mat_clear(R);

    return succes;
}


/* Produit vecteur-matrice */

int reference_vecteur_matrice(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    fmpz_mat_t V, A, R;

    fmpz_mat_init(V, 1, MAT_DIM);
    fmpz_mat_init(A, MAT_DIM, MAT_DIM);
    fmpz_mat_init(R, 1, MAT_DIM);

    ligne_vers_flint(v, V);
    matrice_vers_flint(M, A);

    fmpz_mat_mul(R, V, A);

    int succes = flint_vers_ligne(R, res);

    fmpz_mat_clear(V);
    fmpz_mat_clear(A);
    fmpz_mat_clear(R);

    return succes;
}


/* Produit matrice-matrice */

int reference_matrice_matrice(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM][MAT_DIM])
{
    fmpz_mat_t A, B, C;

    fmpz_mat_init(A, MAT_DIM, MAT_DIM);
    fmpz_mat_init(B, MAT_DIM, MAT_DIM);
    fmpz_mat_init(C, MAT_DIM, MAT_DIM);

    matrice_vers_flint(M1, A);
    matrice_vers_flint(M2, B);

    fmpz_mat_mul(C, A, B);

    int succes = flint_vers_matrice(C, res);

    fmpz_mat_clear(A);
    fmpz_mat_clear(B);
    fmpz_mat_clear(C);

    return succes;
}


/* =========================================
   REFERENCE POUR LES FLOTTANTS : OPENBLAS
   ========================================= */

#else

#include <cblas.h>

#if SCALAR_TYPE == TYPE_FLOAT

    #define BLAS_GEMV cblas_sgemv
    #define BLAS_GEMM cblas_sgemm

#else

    #define BLAS_GEMV cblas_dgemv
    #define BLAS_GEMM cblas_dgemm

#endif


int reference_matrice_vecteur(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    BLAS_GEMV(
        CblasRowMajor,
        CblasNoTrans,
        MAT_DIM,
        MAT_DIM,
        1,
        &M[0][0],
        MAT_DIM,
        v,
        1,
        0,
        res,
        1
    );

    return 1;
}


int reference_vecteur_matrice(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    BLAS_GEMV(
        CblasRowMajor,
        CblasTrans,
        MAT_DIM,
        MAT_DIM,
        1,
        &M[0][0],
        MAT_DIM,
        v,
        1,
        0,
        res,
        1
    );

    return 1;
}


int reference_matrice_matrice(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM][MAT_DIM])
{
    BLAS_GEMM(
        CblasRowMajor,
        CblasNoTrans,
        CblasNoTrans,
        MAT_DIM,
        MAT_DIM,
        MAT_DIM,
        1,
        &M1[0][0],
        MAT_DIM,
        &M2[0][0],
        MAT_DIM,
        0,
        &res[0][0],
        MAT_DIM
    );

    return 1;
}

#endif