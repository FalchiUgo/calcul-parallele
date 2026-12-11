#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <inttypes.h>


/* =========================================
   Types numeriques
   ========================================= */

#define TYPE_INT64  1
#define TYPE_UINT64 2
#define TYPE_FLOAT  3
#define TYPE_DOUBLE 4

#ifndef SCALAR_TYPE
#define SCALAR_TYPE TYPE_INT64
#endif

#if SCALAR_TYPE == TYPE_INT64

    typedef int64_t scalaire_t;

    #define NOM_TYPE "int64"
    #define FORMAT_SCALAIRE "%" PRId64

#elif SCALAR_TYPE == TYPE_UINT64

    typedef uint64_t scalaire_t;

    #define NOM_TYPE "uint64"
    #define FORMAT_SCALAIRE "%" PRIu64

#elif SCALAR_TYPE == TYPE_FLOAT

    typedef float scalaire_t;

    #define NOM_TYPE "float"
    #define FORMAT_SCALAIRE "%.8g"

#elif SCALAR_TYPE == TYPE_DOUBLE

    typedef double scalaire_t;

    #define NOM_TYPE "double"
    #define FORMAT_SCALAIRE "%.16g"

#else

    #error "Type numerique non supporte"

#endif


/* =========================================
   Dimension
   ========================================= */

#ifndef MAT_DIM
#define MAT_DIM 2
#endif


/* =========================================
   Validation
   ========================================= */

#ifndef VALIDATION_SAMPLES
#define VALIDATION_SAMPLES 10
#endif

#ifndef VALIDATION_SEED
#define VALIDATION_SEED 42
#endif


/* =========================================
   Benchmark
   ========================================= */

#ifndef BENCH_WARMUP
#define BENCH_WARMUP 300
#endif

#ifndef BENCH_REPETITIONS
#define BENCH_REPETITIONS 1000
#endif

#ifndef BENCH_SAMPLES
#define BENCH_SAMPLES 30
#endif

#ifndef BENCH_SEED
#define BENCH_SEED 123
#endif


/* =========================================
   Modes de reference
   ========================================= */

#define REF_LIBRARY 1
#define REF_NAIVE   2
#define REF_HYBRID  3

#ifndef REFERENCE_MODE
#define REFERENCE_MODE REF_HYBRID
#endif


/* =========================================
   Selection des algorithmes
   ========================================= */

#ifndef ALGO_SELECTION
#define ALGO_SELECTION "all"
#endif


/* =========================================
   Metadonnees de compilation
   ========================================= */

#ifndef NOM_COMPILATEUR
#define NOM_COMPILATEUR "gcc"
#endif

#ifndef NOM_OPTIMISATION
#define NOM_OPTIMISATION "-O0"
#endif

#ifndef OPTIONS_SUPPLEMENTAIRES
#define OPTIONS_SUPPLEMENTAIRES ""
#endif

#ifndef IDENTIFIANT_CONFIG
#define IDENTIFIANT_CONFIG "inconnue"
#endif


/* =========================================
   Export CSV
   ========================================= */

#ifndef CSV_ENABLED
#define CSV_ENABLED 1
#endif

#ifndef CSV_PATH
#define CSV_PATH "resultats/performances.csv"
#endif


/* =========================================
   Verification des parametres
   ========================================= */

#if MAT_DIM < 1
#error "MAT_DIM doit etre strictement positif"
#endif

#if VALIDATION_SAMPLES < 1
#error "VALIDATION_SAMPLES doit etre strictement positif"
#endif

#if BENCH_WARMUP < 0
#error "BENCH_WARMUP doit etre positif ou nul"
#endif

#if BENCH_REPETITIONS < 1
#error "BENCH_REPETITIONS doit etre strictement positif"
#endif

#if BENCH_SAMPLES < 1
#error "BENCH_SAMPLES doit etre strictement positif"
#endif

#if REFERENCE_MODE < REF_LIBRARY || REFERENCE_MODE > REF_HYBRID
#error "Mode de reference invalide"
#endif

#if CSV_ENABLED != 0 && CSV_ENABLED != 1
#error "CSV_ENABLED doit valoir 0 ou 1"
#endif

/* =========================================================
   CONFIGURATION SIMD
   ========================================================= */

#ifndef ENABLE_AVX512
#define ENABLE_AVX512 0
#endif

#if ENABLE_AVX512 != 0 && ENABLE_AVX512 != 1
#error "ENABLE_AVX512 doit valoir 0 ou 1"
#endif

#if ENABLE_AVX512

    #if SCALAR_TYPE == TYPE_FLOAT
        #define LARGEUR_AVX512 16
    #else
        #define LARGEUR_AVX512 8
    #endif

    #if MAT_DIM % LARGEUR_AVX512 != 0
        #error "Dimension incompatible avec AVX-512"
    #endif

#endif

/* =========================================================
   CONFIGURATION OPENMP SIMD
   ========================================================= */

#ifndef ENABLE_OPENMP_SIMD
#define ENABLE_OPENMP_SIMD 0
#endif

#if ENABLE_OPENMP_SIMD != 0 && ENABLE_OPENMP_SIMD != 1
#error "ENABLE_OPENMP_SIMD doit valoir 0 ou 1"
#endif

#if ENABLE_OPENMP_SIMD

    #if SCALAR_TYPE == TYPE_FLOAT
        #define LARGEUR_OPENMP 16
    #else
        #define LARGEUR_OPENMP 8
    #endif

    #if MAT_DIM % LARGEUR_OPENMP != 0
        #error "Dimension incompatible avec notre etude SIMD"
    #endif

#endif

#define AMPLITUDE 1000000

#endif