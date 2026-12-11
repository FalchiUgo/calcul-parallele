#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

#include "utilitaires.h"


/* =========================================
   Generation aleatoire
   ========================================= */

scalaire_t random_scalaire(void)
{
#if SCALAR_TYPE == TYPE_INT64

    return (scalaire_t)(rand() % 2000001) - 1000000;

#elif SCALAR_TYPE == TYPE_UINT64

    return (scalaire_t)(rand() % 1000001);

#elif SCALAR_TYPE == TYPE_FLOAT

    double u = (double)rand() / RAND_MAX;

    return (float)(2000000.0 * u - 1000000.0);

#elif SCALAR_TYPE == TYPE_DOUBLE

    uint64_t a = (uint64_t)rand() & 0x7FFFFFF;
    uint64_t b = (uint64_t)rand() & 0x3FFFFFF;

    uint64_t r = (a << 26) | b;

    double u = (double)r / 9007199254740992.0;

    return 2000000.0 * u - 1000000.0;

#endif
}


void generer_vecteur(scalaire_t v[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        v[i] = random_scalaire();
    }
}


void generer_matrice(scalaire_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        for (int j = 0; j < MAT_DIM; j++) {

            M[i][j] = random_scalaire();
        }
    }
}


void generer_identite(scalaire_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        for (int j = 0; j < MAT_DIM; j++) {

            M[i][j] = (i == j) ? 1 : 0;
        }
    }
}


/* =========================================
   Affichage
   ========================================= */

void imprimer_vecteur(scalaire_t v[MAT_DIM])
{
    printf("[ ");

    for (int i = 0; i < MAT_DIM; i++) {

        printf(FORMAT_SCALAIRE " ", v[i]);
    }

    printf("]\n");
}


void imprimer_matrice(scalaire_t M[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        printf("[ ");

        for (int j = 0; j < MAT_DIM; j++) {

            printf(FORMAT_SCALAIRE " ", M[i][j]);
        }

        printf("]\n");
    }
}


/* =========================================
   Comparaison de deux scalaires
   ========================================= */

int comparer_scalaires(scalaire_t a, scalaire_t b)
{
#if SCALAR_TYPE == TYPE_INT64 || SCALAR_TYPE == TYPE_UINT64

    return a == b;

#else

    double x = (double)a;
    double y = (double)b;

    if (!isfinite(x) || !isfinite(y))
        return 0;

#if SCALAR_TYPE == TYPE_FLOAT
    const double epsilon = FLT_EPSILON;
#else
    const double epsilon = DBL_EPSILON;
#endif

    const double amplitude = (double)AMPLITUDE;

    double difference = fabs(x - y);

    double echelle = fmax(fabs(x), fabs(y));

    double tolerance_absolue =
        8.0 * epsilon * MAT_DIM * amplitude * amplitude;

    double tolerance_relative =
        8.0 * epsilon * MAT_DIM;

    double tolerance =
        tolerance_absolue + tolerance_relative * echelle;

    if (difference > tolerance)
    {
        fprintf(stderr,
                "Erreur numerique :\n"
                "  Resultat   : %.17g\n"
                "  Reference  : %.17g\n"
                "  Difference : %.17g\n"
                "  Tolerance  : %.17g\n",
                x, y, difference, tolerance);

        return 0;
    }

    return 1;

#endif
}


/* =========================================
   Comparaison de vecteurs
   ========================================= */

int comparer_vecteurs(
    scalaire_t v1[MAT_DIM],
    scalaire_t v2[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        if (!comparer_scalaires(v1[i], v2[i])) {

            return 0;
        }
    }

    return 1;
}


/* =========================================
   Comparaison de matrices
   ========================================= */

int comparer_matrices(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        for (int j = 0; j < MAT_DIM; j++) {

            if (!comparer_scalaires(
                    M1[i][j], M2[i][j])) {

                return 0;
            }
        }
    }

    return 1;
}