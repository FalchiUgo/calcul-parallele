#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "validation.h"
#include "benchmark.h"

int main(void)
{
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

    if (!lancer_benchmarks()) {

        fprintf(stderr, "\nBenchmark echoue.\n");

        return EXIT_FAILURE;
    }

    printf("\nBenchmark termine avec succes.\n");

    return EXIT_SUCCESS;
}