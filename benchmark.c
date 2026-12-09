#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#include "config.h"
#include "catalogue.h"
#include "donnees.h"
#include "utilitaires.h"
#include "reference_benchmark.h"
#include "chronometrage.h"
#include "resultats.h"
#include "benchmark.h"


/* =========================================
   Calcul de la reference
   ========================================= */

static int calculer_reference(
    Operation op,
    Donnees *d)
{
    switch (op) {

        case MV:

            return reference_bench_mv(
                d->A,
                d->v,
                d->ref_vecteur
            );

        case VM:

            return reference_bench_vm(
                d->v,
                d->A,
                d->ref_vecteur
            );

        case MM:

            return reference_bench_mm(
                d->A,
                d->B,
                d->ref_matrice
            );

        default:

            return 0;
    }
}


/* =========================================
   Chronometrage generique
   ========================================= */

static unsigned long long mesurer_algorithme(
    FonctionAlgorithme fonction,
    Donnees *d)
{
    unsigned long long debut;
    unsigned long long fin;

    CHRONO_DEBUT(debut);

    fonction(d);

    CHRONO_FIN(fin);

    return fin - debut;
}


/* =========================================
   Validation C
   ========================================= */

static int verifier_resultat(
    Operation op,
    Donnees *d)
{
    switch (op) {

        case MV:
        case VM:

            return comparer_vecteurs(
                d->res_vecteur,
                d->ref_vecteur
            );

        case MM:

            return comparer_matrices(
                d->res_matrice,
                d->ref_matrice
            );

        default:

            return 0;
    }
}


/* =========================================
   Benchmark d'un algorithme
   ========================================= */

static int benchmark_algorithme(
    const Algorithme *algo,
    Donnees *d)
{
    double somme_minima = 0.0;

    unsigned long long minimum_global = ULLONG_MAX;

    unsigned long long maximum_minima = 0;

    FonctionAlgorithme fonction = algo->fonction;

    /*
     * Chaque algorithme recoit les memes donnees
     * pour une configuration numerique donnee.
     */

    srand(BENCH_SEED);

    printf("\n=== %s ===\n", algo->identifiant);

    printf("%s\n", algo->description);


    for (int e = 0; e < BENCH_SAMPLES; e++) {

        /* Generation des donnees */

        generer_donnees(d);


        /* Calcul de la reference */

        if (!calculer_reference(algo->operation, d)) {

            fprintf(
                stderr,
                "Erreur reference : %s, echantillon %d\n",
                algo->identifiant,
                e + 1
            );

            return 0;
        }


        /* Chauffage des caches */

        for (int c = 0; c < BENCH_WARMUP; c++) {

            fonction(d);
        }


        /* Mesures */

        unsigned long long minimum = ULLONG_MAX;

        for (int r = 0; r < BENCH_REPETITIONS; r++) {

            unsigned long long duree =
                mesurer_algorithme(fonction, d);

            if (duree < minimum) {

                minimum = duree;
            }
        }


        /* Validation C */

        if (!verifier_resultat(algo->operation, d)) {

            fprintf(
                stderr,
                "Resultat incorrect : %s, echantillon %d\n",
                algo->identifiant,
                e + 1
            );

            return 0;
        }


        /* Statistiques */

        somme_minima += (double)minimum;

        if (minimum < minimum_global) {

            minimum_global = minimum;
        }

        if (minimum > maximum_minima) {

            maximum_minima = minimum;
        }


        /* Enregistrement CSV */

        if (!enregistrer_resultat(
                algo,
                e + 1,
                minimum)) {

            fprintf(stderr, "Erreur d'ecriture CSV.\n");

            return 0;
        }


        /* Affichage */

        printf(
            "Echantillon %2d/%d : %llu TSC - OK\n",
            e + 1,
            BENCH_SAMPLES,
            minimum
        );
    }


    /* Statistiques finales */

    double moyenne = somme_minima / BENCH_SAMPLES;

    printf("\nMoyenne des minima : %.2f TSC\n", moyenne);

    printf("Plus petit minimum : %llu TSC\n",
           minimum_global);

    printf("Plus grand minimum : %llu TSC\n",
           maximum_minima);

    return 1;
}


/* =========================================
   Campagne complete
   ========================================= */

int lancer_benchmarks(void)
{
    Donnees *d = allouer_donnees();

    if (d == NULL) {

        fprintf(stderr, "Erreur d'allocation.\n");

        return 0;
    }

    printf("\n=== CAMPAGNE DE BENCHMARK ===\n");

    printf("Configuration : %s\n", IDENTIFIANT_CONFIG);

    printf("Compilateur   : %s\n", NOM_COMPILATEUR);

    printf("Version       : %s\n", __VERSION__);

    printf("Type          : %s\n", NOM_TYPE);

    printf("Taille type   : %zu octets\n",
           sizeof(scalaire_t));

    printf("Dimension     : %d\n", MAT_DIM);

    printf("Memoire       : %.2f Kio\n",
           sizeof(Donnees) / 1024.0);

    printf("Optimisation  : %s\n", NOM_OPTIMISATION);

    printf("Options       : %s\n",
           OPTIONS_SUPPLEMENTAIRES);

    printf("Selection     : %s\n", ALGO_SELECTION);

    printf("Chauffage     : %d\n", BENCH_WARMUP);

    printf("Repetitions   : %d\n", BENCH_REPETITIONS);

    printf("Echantillons  : %d\n", BENCH_SAMPLES);

    printf("Graine        : %d\n", BENCH_SEED);

    printf("Chronometrage : %s\n", nom_chronometrage());

    printf("Reference     : %s\n", nom_mode_reference());


    if (!ouvrir_resultats()) {

        fprintf(stderr, "Impossible d'ouvrir le CSV.\n");

        liberer_donnees(d);

        return 0;
    }


    int succes = 1;

    for (size_t i = 0; i < taille_catalogue; i++) {

        const Algorithme *algo = &catalogue[i];

        if (!algorithme_selectionne(algo)) {

            continue;
        }

        if (!benchmark_algorithme(algo, d)) {

            succes = 0;

            break;
        }
    }


    if (!fermer_resultats()) {

        fprintf(stderr, "Erreur de fermeture du CSV.\n");

        succes = 0;
    }

    liberer_donnees(d);

    return succes;
}