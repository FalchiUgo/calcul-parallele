#ifndef CONFIG_H
#define CONFIG_H

/* Dimension des matrices */

#ifndef MAT_DIM
#define MAT_DIM 2
#endif


/* Parametres de validation */

#ifndef VALIDATION_SAMPLES
#define VALIDATION_SAMPLES 10
#endif

#ifndef VALIDATION_SEED
#define VALIDATION_SEED 42
#endif


/* Parametres du benchmark */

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


/* Verification des parametres */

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

#endif