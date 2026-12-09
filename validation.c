#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "catalogue.h"
#include "donnees.h"
#include "reference.h"
#include "utilitaires.h"
#include "validation.h"


/* =========================================
   Calcul de la reference independante
   ========================================= */

static int calculer_reference(
    Operation op,
    Donnees *d)
{
    switch (op) {

        case MV:

            return reference_matrice_vecteur(
                d->A,
                d->v,
                d->ref_vecteur
            );

        case VM:

            return reference_vecteur_matrice(
                d->v,
                d->A,
                d->ref_vecteur
            );

        case MM:

            return reference_matrice_matrice(
                d->A,
                d->B,
                d->ref_matrice
            );

        default:

            return 0;
    }
}


/* =========================================
   Initialisation volontairement non nulle
   ========================================= */

static void preparer_resultat(
    Operation op,
    Donnees *d)
{
    if (op == MM) {

        for (int i = 0; i < MAT_DIM; i++) {

            for (int j = 0; j < MAT_DIM; j++) {

                d->res_matrice[i][j] = 123;
            }
        }

    } else {

        for (int i = 0; i < MAT_DIM; i++) {

            d->res_vecteur[i] = 123;
        }
    }
}


/* =========================================
   Comparaison avec la reference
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
   Validation d'un algorithme
   ========================================= */

static int valider_un_algorithme(
    const Algorithme *algo,
    Donnees *d)
{
    int erreurs = 0;

    srand(VALIDATION_SEED);

    for (int e = 0; e < VALIDATION_SAMPLES; e++) {

        generer_donnees(d);

        if (!calculer_reference(algo->operation, d)) {

            fprintf(
                stderr,
                "Erreur de reference : %s, test %d\n",
                algo->identifiant,
                e + 1
            );

            return 0;
        }

        preparer_resultat(algo->operation, d);

        algo->fonction(d);

        if (!verifier_resultat(algo->operation, d)) {

            erreurs++;

            fprintf(
                stderr,
                "Erreur : %s, test %d\n",
                algo->identifiant,
                e + 1
            );
        }
    }

    printf(
        "%-15s : %d/%d tests reussis\n",
        algo->identifiant,
        VALIDATION_SAMPLES - erreurs,
        VALIDATION_SAMPLES
    );

    return erreurs == 0;
}


/* =========================================
   Validation du catalogue
   ========================================= */

int valider_algorithmes(void)
{
    Donnees *d = allouer_donnees();

    if (d == NULL) {

        fprintf(stderr, "Erreur d'allocation.\n");

        return 0;
    }

    printf("\n=== VALIDATION INITIALE ===\n");

    printf("Type          : %s\n", NOM_TYPE);

    printf("Dimension     : %d\n", MAT_DIM);

    printf("Echantillons  : %d\n", VALIDATION_SAMPLES);

    printf("Graine        : %d\n", VALIDATION_SEED);

    printf("\n=== RESULTATS ===\n");

    int succes = 1;

    for (size_t i = 0; i < taille_catalogue; i++) {

        const Algorithme *algo = &catalogue[i];

        /*
         * En mode hybride, les algorithmes naifs
         * doivent egalement etre valides, puisqu'ils
         * serviront de reference au benchmark.
         */

        int selection = algorithme_selectionne(algo);

#if REFERENCE_MODE == REF_HYBRID

        if (!selection) {

            const char *id = algo->identifiant;

            /*
             * Les trois references naives occupent
             * actuellement les trois premieres
             * positions du catalogue.
             */

            (void)id;

            if (i < 3) {

                selection = 1;
            }
        }

#endif

        if (!selection) {

            continue;
        }

        if (!valider_un_algorithme(algo, d)) {

            succes = 0;
        }
    }

    liberer_donnees(d);

    return succes;
}