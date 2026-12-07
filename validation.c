#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "algorithmes.h"
#include "utilitaires.h"
#include "reference.h"
#include "validation.h"


int valider_algorithmes(void)
{
    int64_t A[MAT_DIM][MAT_DIM];
    int64_t B[MAT_DIM][MAT_DIM];
    int64_t v[MAT_DIM];

    int64_t res_MV[MAT_DIM];
    int64_t ref_MV[MAT_DIM];

    int64_t res_VM[MAT_DIM];
    int64_t ref_VM[MAT_DIM];

    int64_t res_MM[MAT_DIM][MAT_DIM];
    int64_t ref_MM[MAT_DIM][MAT_DIM];

    int erreurs_MV = 0;
    int erreurs_VM = 0;
    int erreurs_MM = 0;

    srand(VALIDATION_SEED);

    printf("\n=== VALIDATION INITIALE ===\n");

    printf("Dimension : %d\n", MAT_DIM);
    printf("Echantillons : %d\n", VALIDATION_SAMPLES);

    for (int e = 0; e < VALIDATION_SAMPLES; e++) {

        /* Generation des donnees */

        generer_matrice(A);
        generer_matrice(B);
        generer_vecteur(v);


        /* Calcul des references */

        if (!reference_matrice_vecteur(A, v, ref_MV) ||
            !reference_vecteur_matrice(v, A, ref_VM) ||
            !reference_matrice_matrice(A, B, ref_MM)) {

            fprintf(stderr,
                    "Reference non representable : test %d\n",
                    e + 1);

            return 0;
        }


        /* Execution de nos algorithmes */

        produit_matrice_vecteur(A, v, res_MV);

        produit_vecteur_matrice(v, A, res_VM);

        produit_matrice_matrice(A, B, res_MM);


        /* Comparaison des resultats */

        if (!comparer_vecteurs(res_MV, ref_MV)) {

            erreurs_MV++;

            printf("Erreur MV : test %d\n", e + 1);
        }

        if (!comparer_vecteurs(res_VM, ref_VM)) {

            erreurs_VM++;

            printf("Erreur VM : test %d\n", e + 1);
        }

        if (!comparer_matrices(res_MM, ref_MM)) {

            erreurs_MM++;

            printf("Erreur MM : test %d\n", e + 1);
        }
    }


    /* Bilan de la validation */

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


    return erreurs_MV == 0 &&
           erreurs_VM == 0 &&
           erreurs_MM == 0;
}