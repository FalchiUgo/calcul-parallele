#include <stdio.h>
#include "Ressources/ccount.h"

int main(void)
{
    unsigned long long debut;
    unsigned long long fin;
    unsigned long long duree;

    for (int i = 0; i < 20; i++) {

        STAMP(debut);

        STAMP(fin);

        duree = fin - debut;

        printf("Mesure %2d : %llu\n",
               i + 1, duree);
    }

    return 0;
}