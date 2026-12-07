#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "algorithmes.h"
#include "utilitaires.h"
#include "reference.h"
#include "validation.h"
#include "donnees.h"


int valider_algorithmes(void)
{
    Donnees *d = allouer_donnees();

    if (d == NULL) {

        fprintf(stderr, "Erreur d'allocation memoire.\n");

        return 0;
    }


    int erreurs_MV = 0;
    int erreurs_VM = 0;
    int erreurs_MM = 0;

    srand(VALIDATION_SEED);


    printf("\n=== VALIDATION INITIALE ===\n");

    printf("Dimension : %d\n", MAT_DIM);
    printf("Echantillons : %d\n", VALIDATION_SAMPLES);


    for (int e = 0; e < VALIDATION_SAMPLES; e++) {

        generer_donnees(d);


        /* Matrice-vecteur */

        if (!reference_matrice_vecteur(
                d->A, d->v, d->ref_vecteur)) {

            fprintf(stderr, "Erreur de reference MV.\n");

            liberer_donnees(d);

            return 0;
        }

        produit_matrice_vecteur(
            d->A, d->v, d->res_vecteur);

        if (!comparer_vecteurs(
                d->res_vecteur, d->ref_vecteur)) {

            erreurs_MV++;

            printf("Erreur MV : test %d\n", e + 1);
        }


        /* Vecteur-matrice */

        if (!reference_vecteur_matrice(
                d->v, d->A, d->ref_vecteur)) {

            fprintf(stderr, "Erreur de reference VM.\n");

            liberer_donnees(d);

            return 0;
        }

        produit_vecteur_matrice(
            d->v, d->A, d->res_vecteur);

        if (!comparer_vecteurs(
                d->res_vecteur, d->ref_vecteur)) {

            erreurs_VM++;

            printf("Erreur VM : test %d\n", e + 1);
        }


        /* Matrice-matrice */

        if (!reference_matrice_matrice(
                d->A, d->B, d->ref_matrice)) {

            fprintf(stderr, "Erreur de reference MM.\n");

            liberer_donnees(d);

            return 0;
        }

        produit_matrice_matrice(
            d->A, d->B, d->res_matrice);

        if (!comparer_matrices(
                d->res_matrice, d->ref_matrice)) {

            erreurs_MM++;

            printf("Erreur MM : test %d\n", e + 1);
        }
    }


    printf("\n=== RESULTATS ===\n");

    printf("Matrice-vecteur : %d/%d tests reussis\n",
           VALIDATION_SAMPLES - erreurs_MV,
           VALIDATION_SAMPLES);

    printf("Vecteur-matrice : %d/%d tests reussis\n",
           VALIDATION_SAMPLES - erreurs_VM,
           VALIDATION_SAMPLES);

    printf("Matrice-matrice : %d/%d tests reussis\n",
           VALIDATION_SAMPLES - erreurs_MM,
           VALIDATION_SAMPLES);


    liberer_donnees(d);


    return erreurs_MV == 0 &&
           erreurs_VM == 0 &&
           erreurs_MM == 0;
}