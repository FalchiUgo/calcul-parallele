#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

#include "config.h"
#include "algorithmes.h"
#include "utilitaires.h"
#include "reference.h"
#include "benchmark.h"

#include "Ressources/ccount.h"


/* Identification des operations */

typedef enum {
    MV,
    VM,
    MM
} Operation;


/* Regroupement des donnees */

typedef struct {

    int64_t A[MAT_DIM][MAT_DIM];
    int64_t B[MAT_DIM][MAT_DIM];

    int64_t v[MAT_DIM];

    int64_t res_vecteur[MAT_DIM];
    int64_t ref_vecteur[MAT_DIM];

    int64_t res_matrice[MAT_DIM][MAT_DIM];
    int64_t ref_matrice[MAT_DIM][MAT_DIM];

} Donnees;


/* Nom de l'operation */

static const char *nom_operation(Operation op)
{
    switch (op) {

        case MV:
            return "Matrice-vecteur";

        case VM:
            return "Vecteur-matrice";

        case MM:
            return "Matrice-matrice";

        default:
            return "Operation inconnue";
    }
}


/* Generation des donnees */

static void generer_donnees(Donnees *d)
{
    generer_matrice(d->A);
    generer_matrice(d->B);
    generer_vecteur(d->v);
}


/* Calcul de la reference FLINT */

static int calculer_reference(Operation op, Donnees *d)
{
    switch (op) {

        case MV:
            return reference_matrice_vecteur(
                d->A, d->v, d->ref_vecteur);

        case VM:
            return reference_vecteur_matrice(
                d->v, d->A, d->ref_vecteur);

        case MM:
            return reference_matrice_matrice(
                d->A, d->B, d->ref_matrice);

        default:
            return 0;
    }
}


/* Execution sans chronometrage */

static void executer_operation(Operation op, Donnees *d)
{
    switch (op) {

        case MV:
            produit_matrice_vecteur(
                d->A, d->v, d->res_vecteur);
            break;

        case VM:
            produit_vecteur_matrice(
                d->v, d->A, d->res_vecteur);
            break;

        case MM:
            produit_matrice_matrice(
                d->A, d->B, d->res_matrice);
            break;
    }
}


/* Execution chronometree */

static unsigned long long mesurer_operation(
    Operation op, Donnees *d)
{
    unsigned long long debut;
    unsigned long long fin;

    switch (op) {

        case MV:

            STAMP(debut);

            produit_matrice_vecteur(
                d->A, d->v, d->res_vecteur);

            STAMP(fin);

            break;


        case VM:

            STAMP(debut);

            produit_vecteur_matrice(
                d->v, d->A, d->res_vecteur);

            STAMP(fin);

            break;


        case MM:

            STAMP(debut);

            produit_matrice_matrice(
                d->A, d->B, d->res_matrice);

            STAMP(fin);

            break;


        default:
            return ULLONG_MAX;
    }

    return fin - debut;
}


/* Validation C */

static int verifier_resultat(Operation op, Donnees *d)
{
    switch (op) {

        case MV:
        case VM:

            return comparer_vecteurs(
                d->res_vecteur, d->ref_vecteur);

        case MM:

            return comparer_matrices(
                d->res_matrice, d->ref_matrice);

        default:
            return 0;
    }
}


/* Benchmark d'une operation */

static int benchmark_operation(Operation op, Donnees *d)
{
    double somme_minima = 0.0;

    unsigned long long minimum_global = ULLONG_MAX;
    unsigned long long maximum_minima = 0;


    /* Reinitialisation de la graine */

    srand(BENCH_SEED);

    printf("\n=== %s ===\n", nom_operation(op));


    for (int e = 0; e < BENCH_SAMPLES; e++) {

        /* Generation des donnees */

        generer_donnees(d);


        /* Reference independante */

        if (!calculer_reference(op, d)) {

            fprintf(stderr,
                    "Erreur de reference : echantillon %d\n",
                    e + 1);

            return 0;
        }


        /* Chauffage des caches */

        for (int c = 0; c < BENCH_WARMUP; c++) {

            executer_operation(op, d);
        }


        /* Mesures */

        unsigned long long minimum = ULLONG_MAX;

        for (int r = 0; r < BENCH_REPETITIONS; r++) {

            unsigned long long duree =
                mesurer_operation(op, d);

            if (duree < minimum) {

                minimum = duree;
            }
        }


        /* Validation C */

        if (!verifier_resultat(op, d)) {

            fprintf(stderr,
                    "Resultat incorrect : %s, echantillon %d\n",
                    nom_operation(op), e + 1);

            return 0;
        }


        /* Statistiques */

        somme_minima += (double) minimum;

        if (minimum < minimum_global) {

            minimum_global = minimum;
        }

        if (minimum > maximum_minima) {

            maximum_minima = minimum;
        }


        printf("Echantillon %2d/%d : %llu TSC - OK\n",
               e + 1,
               BENCH_SAMPLES,
               minimum);
    }


    /* Moyenne des minima */

    double moyenne = somme_minima / BENCH_SAMPLES;


    printf("\nMoyenne des minima : %.2f TSC\n", moyenne);

    printf("Plus petit minimum : %llu TSC\n",
           minimum_global);

    printf("Plus grand minimum : %llu TSC\n",
           maximum_minima);

    return 1;
}


/* Lancement de la campagne complete */

int lancer_benchmarks(void)
{
    Donnees *d = malloc(sizeof *d);

    if (d == NULL) {

        fprintf(stderr, "Erreur d'allocation memoire.\n");

        return 0;
    }


    printf("\n=== CAMPAGNE DE BENCHMARK ===\n");

    printf("Dimension   : %d\n", MAT_DIM);
    printf("Chauffage   : %d\n", BENCH_WARMUP);
    printf("Repetitions : %d\n", BENCH_REPETITIONS);
    printf("Echantillons: %d\n", BENCH_SAMPLES);
    printf("Graine      : %d\n", BENCH_SEED);


    int succes =
        benchmark_operation(MV, d) &&
        benchmark_operation(VM, d) &&
        benchmark_operation(MM, d);


    free(d);

    return succes;
}