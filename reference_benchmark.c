#include "reference_benchmark.h"
#include "reference.h"
#include "algorithmes.h"


const char *nom_mode_reference(void)
{
#if REFERENCE_MODE == REF_LIBRARY

    return "Bibliotheque";

#elif REFERENCE_MODE == REF_NAIVE

    return "Naif";

#else

    return "Hybride";

#endif
}


int reference_bench_mv(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
#if REFERENCE_MODE == REF_LIBRARY

    return reference_matrice_vecteur(M, v, res);

#else

    produit_matrice_vecteur(M, v, res);

    return 1;

#endif
}


int reference_bench_vm(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
#if REFERENCE_MODE == REF_LIBRARY

    return reference_vecteur_matrice(v, M, res);

#else

    produit_vecteur_matrice(v, M, res);

    return 1;

#endif
}


int reference_bench_mm(
    scalaire_t M1[MAT_DIM][MAT_DIM],
    scalaire_t M2[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM][MAT_DIM])
{
#if REFERENCE_MODE == REF_LIBRARY

    return reference_matrice_matrice(M1, M2, res);

#else

    produit_matrice_matrice(M1, M2, res);

    return 1;

#endif
}