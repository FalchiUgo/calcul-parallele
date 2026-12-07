#ifndef CHRONOMETRAGE_H
#define CHRONOMETRAGE_H

#include "Ressources/ccount.h"

/*
 * Modes de chronometrage :
 *
 * 0 : STAMP original du professeur
 * 1 : RDTSC avec barrieres LFENCE
 */

#ifndef CHRONO_MODE
#define CHRONO_MODE 1
#endif

#if CHRONO_MODE != 0 && CHRONO_MODE != 1
#error "CHRONO_MODE doit valoir 0 ou 1"
#endif

#if !defined(__x86_64__)
#error "Ce module necessite une architecture x86-64"
#endif


/* Lecture du compteur avec barrieres */

static inline unsigned long long lire_tsc_securise(void)
{
    unsigned int lo;
    unsigned int hi;

    __asm__ __volatile__ (

        "lfence\n\t"
        "rdtsc\n\t"
        "lfence\n\t"

        : "=a"(lo), "=d"(hi)
        :
        : "memory"
    );

    return ((unsigned long long) lo) |
           (((unsigned long long) hi) << 32);
}


/* Selection de la methode de chronometrage */

static inline unsigned long long lire_compteur(void)
{
#if CHRONO_MODE == 0

    unsigned long long compteur;

    STAMP(compteur);

    return compteur;

#else

    return lire_tsc_securise();

#endif
}


/* Interface utilisee par le benchmark */

#define CHRONO_DEBUT(C) \
    do { (C) = lire_compteur(); } while (0)

#define CHRONO_FIN(C) \
    do { (C) = lire_compteur(); } while (0)


/* Nom de la methode utilisee */

static inline const char *nom_chronometrage(void)
{
#if CHRONO_MODE == 0

    return "RDTSC original";

#else

    return "RDTSC avec LFENCE";

#endif
}

#endif