#include <stdlib.h>
#include <immintrin.h>

#include "simd_avx512.h"

/* ABSTRACTION DES TYPES VECTORIELS */

#if SCALAR_TYPE == TYPE_DOUBLE

    typedef __m512d vecteur_simd_t;

    #define SIMD_WIDTH 8
    #define SIMD_ZERO()       _mm512_setzero_pd()
    #define SIMD_SET1(x)      _mm512_set1_pd(x)
    #define SIMD_LOAD(p)      _mm512_loadu_pd(p)
    #define SIMD_STORE(p, v)  _mm512_storeu_pd(p, v)
    #define SIMD_MADD(a,b,c)  _mm512_fmadd_pd(a,b,c)
    #define SIMD_REDUCE(v)    _mm512_reduce_add_pd(v)

#elif SCALAR_TYPE == TYPE_FLOAT

    typedef __m512 vecteur_simd_t;

    #define SIMD_WIDTH 16
    #define SIMD_ZERO()       _mm512_setzero_ps()
    #define SIMD_SET1(x)      _mm512_set1_ps(x)
    #define SIMD_LOAD(p)      _mm512_loadu_ps(p)
    #define SIMD_STORE(p, v)  _mm512_storeu_ps(p, v)
    #define SIMD_MADD(a,b,c)  _mm512_fmadd_ps(a,b,c)
    #define SIMD_REDUCE(v)    _mm512_reduce_add_ps(v)

#elif SCALAR_TYPE == TYPE_INT64 || SCALAR_TYPE == TYPE_UINT64

    typedef __m512i vecteur_simd_t;

    #define SIMD_WIDTH 8
    #define SIMD_ZERO()       _mm512_setzero_si512()
    #define SIMD_SET1(x)      _mm512_set1_epi64((long long)(x))
    #define SIMD_LOAD(p)      _mm512_loadu_si512(p)
    #define SIMD_STORE(p, v)  _mm512_storeu_si512(p, v)

    #define SIMD_MADD(a,b,c) \
        _mm512_add_epi64(_mm512_mullo_epi64(a,b),c)

    #define SIMD_REDUCE(v) \
        ((scalaire_t)_mm512_reduce_add_epi64(v))

#else

    #error "Type SIMD non supporte"

#endif


/* 2. VERIFICATION DE LA DIMENSION */

#if MAT_DIM % SIMD_WIDTH != 0
    #error "MAT_DIM doit etre un multiple de SIMD_WIDTH"
#endif


/* =========================================================
   3. FONCTIONS D'INITIALISATION
   ========================================================= */

static void initialiser_vecteur_simd(
    scalaire_t v[MAT_DIM])
{
    vecteur_simd_t zero = SIMD_ZERO();

    for (int i = 0; i < MAT_DIM; i += SIMD_WIDTH) {
        SIMD_STORE(&v[i], zero);
    }
}


static void initialiser_matrice_simd(
    scalaire_t M[MAT_DIM][MAT_DIM])
{
    vecteur_simd_t zero = SIMD_ZERO();

    for (int i = 0; i < MAT_DIM; i++) {
        for (int j = 0; j < MAT_DIM; j += SIMD_WIDTH) {
            SIMD_STORE(&M[i][j], zero);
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


/* PRODUIT MATRICE-VECTEUR AVX-512 */

void mv_avx512(
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t v[MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    for (int i = 0; i < MAT_DIM; i++) {

        vecteur_simd_t acc = SIMD_ZERO();

        for (int j = 0; j < MAT_DIM; j += SIMD_WIDTH) {

            vecteur_simd_t a = SIMD_LOAD(&M[i][j]);
            vecteur_simd_t b = SIMD_LOAD(&v[j]);

            acc = SIMD_MADD(a, b, acc);
        }

        res[i] = SIMD_REDUCE(acc);
    }
}


/* PRODUIT VECTEUR-MATRICE AVX-512 */

void vm_avx512(
    scalaire_t v[MAT_DIM],
    scalaire_t M[MAT_DIM][MAT_DIM],
    scalaire_t res[MAT_DIM])
{
    initialiser_vecteur_simd(res);

    for (int j = 0; j < MAT_DIM; j++) {

        vecteur_simd_t a = SIMD_SET1(v[j]);

        for (int i = 0; i < MAT_DIM; i += SIMD_WIDTH) {

            vecteur_simd_t b = SIMD_LOAD(&M[j][i]);
            vecteur_simd_t c = SIMD_LOAD(&res[i]);

            c = SIMD_MADD(a, b, c);

            SIMD_STORE(&res[i], c);
        }
    }
}


/* PRODUIT MATRICE-MATRICE AVX-512 IKJ */

void mm_avx512(
    scalaire_t A[MAT_DIM][MAT_DIM],
    scalaire_t B[MAT_DIM][MAT_DIM],
    scalaire_t C[MAT_DIM][MAT_DIM])
{
    initialiser_matrice_simd(C);

    for (int i = 0; i < MAT_DIM; i++) {
        for (int k = 0; k < MAT_DIM; k++) {

            vecteur_simd_t a = SIMD_SET1(A[i][k]);

            for (int j = 0; j < MAT_DIM; j += SIMD_WIDTH) {

                vecteur_simd_t b = SIMD_LOAD(&B[k][j]);
                vecteur_simd_t c = SIMD_LOAD(&C[i][j]);

                c = SIMD_MADD(a, b, c);

                SIMD_STORE(&C[i][j], c);
            }
        }
    }
}


/* PRODUIT MATRICE-MATRICE TRANSPOSE AVX-512 */

void mm_trans_avx512(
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

            vecteur_simd_t acc = SIMD_ZERO();

            for (int k = 0; k < MAT_DIM; k += SIMD_WIDTH) {

                vecteur_simd_t a = SIMD_LOAD(&A[i][k]);
                vecteur_simd_t b = SIMD_LOAD(&T[j][k]);

                acc = SIMD_MADD(a, b, acc);
            }

            C[i][j] = SIMD_REDUCE(acc);
        }
    }

    free(T);
}