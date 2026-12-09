#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "catalogue.h"
#include "validation.h"
#include "benchmark.h"


int main(int argc, char *argv[])
{
    afficher_catalogue();


    /* Affichage du catalogue uniquement */

    if (argc == 2 &&
        strcmp(argv[1], "--list") == 0) {

        return EXIT_SUCCESS;
    }


    /* Verification de la selection */

    if (nombre_algorithmes_selectionnes() == 0) {

        fprintf(
            stderr,
            "\nAucun algorithme ne correspond a : %s\n",
            ALGO_SELECTION
        );

        return EXIT_FAILURE;
    }


    /* Validation independante */

#if REFERENCE_MODE != REF_NAIVE

    if (!valider_algorithmes()) {

        fprintf(stderr, "\nValidation echouee.\n");

        return EXIT_FAILURE;
    }

    printf("\nValidation reussie.\n");

#else

    printf("\nATTENTION : reference naive uniquement.\n");

    printf("Validation independante desactivee.\n");

#endif


    /* Benchmark */

    if (!lancer_benchmarks()) {

        fprintf(stderr, "\nBenchmark echoue.\n");

        return EXIT_FAILURE;
    }

    printf("\nBenchmark termine avec succes.\n");

    return EXIT_SUCCESS;
}