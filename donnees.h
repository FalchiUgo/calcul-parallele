#ifndef DONNEES_H
#define DONNEES_H

#include "config.h"

typedef struct {

    scalaire_t A[MAT_DIM][MAT_DIM];
    scalaire_t B[MAT_DIM][MAT_DIM];

    scalaire_t v[MAT_DIM];

    scalaire_t res_vecteur[MAT_DIM];
    scalaire_t ref_vecteur[MAT_DIM];

    scalaire_t res_matrice[MAT_DIM][MAT_DIM];
    scalaire_t ref_matrice[MAT_DIM][MAT_DIM];

} Donnees;


Donnees *allouer_donnees(void);

void liberer_donnees(Donnees *d);

void generer_donnees(Donnees *d);

#endif