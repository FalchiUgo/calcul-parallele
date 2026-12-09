#ifndef RESULTATS_H
#define RESULTATS_H

#include "catalogue.h"


int ouvrir_resultats(void);

int enregistrer_resultat(
    const Algorithme *algo,
    int echantillon,
    unsigned long long minimum
);

int fermer_resultats(void);

#endif