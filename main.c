#include <stdio.h>
#include <stdlib.h>

#include "validation.h"
#include "benchmark.h"


int main(void)
{
    if (!valider_algorithmes()) {

        fprintf(stderr, "\nValidation echouee.\n");

        return EXIT_FAILURE;
    }

    printf("\nValidation reussie.\n");


    if (!lancer_benchmarks()) {

        fprintf(stderr, "\nBenchmark echoue.\n");

        return EXIT_FAILURE;
    }

    printf("\nBenchmark termine avec succes.\n");

    return EXIT_SUCCESS;
}