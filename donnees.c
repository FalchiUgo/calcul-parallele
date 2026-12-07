#include <stdlib.h>

#include "donnees.h"
#include "utilitaires.h"


Donnees *allouer_donnees(void)
{
    return malloc(sizeof(Donnees));
}


void liberer_donnees(Donnees *d)
{
    free(d);
}


void generer_donnees(Donnees *d)
{
    generer_matrice(d->A);
    generer_matrice(d->B);
    generer_vecteur(d->v);
}