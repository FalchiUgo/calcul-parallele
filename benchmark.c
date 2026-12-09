#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#include "config.h"
#include "algorithmes.h"
#include "utilitaires.h"
#include "reference_benchmark.h"
#include "benchmark.h"
#include "donnees.h"
#include "chronometrage.h"


typedef enum {
    MV,
    VM,
    MM
} Operation;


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


static int calculer_reference(Operation op, Donnees *d)
{
    switch (op) {

        case MV:

            return reference_bench_mv(
                d->A, d->v, d->ref_vecteur);

        case VM:

            return reference_bench_vm(
                d->v, d->A, d->ref_vecteur);

        case MM:

            return reference_bench_mm(
                d->A, d->B, d->ref_matrice);

        default:
            return 0;
    }
}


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


static unsigned long long mesurer_operation(
    Operation op, Donnees *d)
{
    unsigned long long debut;
    unsigned long long fin;

    switch (op) {

        case MV:

            CHRONO_DEBUT(debut);

            produit_matrice_vecteur(
                d->A, d->v, d->res_vecteur);

            CHRONO_FIN(fin);

            break;

        case VM:

            CHRONO_DEBUT(debut);

            produit_vecteur_matrice(
                d->v, d->A, d->res_vecteur);

            CHRONO_FIN(fin);

            break;

        case MM:

            CHRONO_DEBUT(debut);

            produit_matrice_matrice(
                d->A, d->B, d->res_matrice);

            CHRONO_FIN(fin);

            break;

        default:
            return ULLONG_MAX;
    }

    return fin - debut;
}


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


static int benchmark_operation(Operation op, Donnees *d)
{
    double somme_minima = 0.0;

    unsigned long long minimum_global = ULLONG_MAX;
    unsigned long long maximum_minima = 0;

    srand(BENCH_SEED);

    printf("\n=== %s ===\n", nom_operation(op));

    for (int e = 0; e < BENCH_SAMPLES; e++) {

        generer_donnees(d);

        if (!calculer_reference(op, d)) {

            fprintf(stderr,
                    "Erreur de reference : echantillon %d\n",
                    e + 1);

            return 0;
        }

        for (int c = 0; c < BENCH_WARMUP; c++) {

            executer_operation(op, d);
        }

        unsigned long long minimum = ULLONG_MAX;

        for (int r = 0; r < BENCH_REPETITIONS; r++) {

            unsigned long long duree =
                mesurer_operation(op, d);

            if (duree < minimum) {

                minimum = duree;
            }
        }

        if (!verifier_resultat(op, d)) {

            fprintf(stderr,
                    "Resultat incorrect : %s, echantillon %d\n",
                    nom_operation(op), e + 1);

            return 0;
        }

        somme_minima += (double)minimum;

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

    double moyenne = somme_minima / BENCH_SAMPLES;

    printf("\nMoyenne des minima : %.2f TSC\n", moyenne);

    printf("Plus petit minimum : %llu TSC\n",
           minimum_global);

    printf("Plus grand minimum : %llu TSC\n",
           maximum_minima);

    return 1;
}


int lancer_benchmarks(void)
{
    Donnees *d = allouer_donnees();

    if (d == NULL) {

        fprintf(stderr, "Erreur d'allocation memoire.\n");

        return 0;
    }

    printf("\n=== CAMPAGNE DE BENCHMARK ===\n");

    printf("Type          : %s\n", NOM_TYPE);

    printf("Taille type   : %zu octets\n",
           sizeof(scalaire_t));

    printf("Dimension     : %d\n", MAT_DIM);

    printf("Memoire       : %.2f Kio\n",
           sizeof(Donnees) / 1024.0);

    printf("Chauffage     : %d\n", BENCH_WARMUP);

    printf("Repetitions   : %d\n", BENCH_REPETITIONS);

    printf("Echantillons  : %d\n", BENCH_SAMPLES);

    printf("Graine        : %d\n", BENCH_SEED);

    printf("Chronometrage : %s\n", nom_chronometrage());

    printf("Reference     : %s\n", nom_mode_reference());

    int succes =
        benchmark_operation(MV, d) &&
        benchmark_operation(VM, d) &&
        benchmark_operation(MM, d);

    liberer_donnees(d);

    return succes;
}