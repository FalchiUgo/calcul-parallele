#include <stdio.h>
#include <string.h>

#include "catalogue.h"
#include "algorithmes.h"
#include "config.h"


/* =========================================
   Adaptateurs des algorithmes naifs
   ========================================= */

static void adapter_mv_naif(Donnees *d)
{
    produit_matrice_vecteur(
        d->A,
        d->v,
        d->res_vecteur
    );
}


static void adapter_vm_naif(Donnees *d)
{
    produit_vecteur_matrice(
        d->v,
        d->A,
        d->res_vecteur
    );
}


static void adapter_mm_naif(Donnees *d)
{
    produit_matrice_matrice(
        d->A,
        d->B,
        d->res_matrice
    );
}


/* =========================================
   Catalogue centralise
   ========================================= */

const Algorithme catalogue[] = {

    {
        "mv_naif",
        "Produit matrice-vecteur naif",
        MV,
        adapter_mv_naif
    },

    {
        "vm_naif",
        "Produit vecteur-matrice naif",
        VM,
        adapter_vm_naif
    },

    {
        "mm_naif",
        "Produit matrice-matrice naif ijk",
        MM,
        adapter_mm_naif
    }

};


const size_t taille_catalogue =
    sizeof(catalogue) / sizeof(catalogue[0]);


/* =========================================
   Identification des operations
   ========================================= */

const char *nom_operation(Operation op)
{
    switch (op) {

        case MV:
            return "MV";

        case VM:
            return "VM";

        case MM:
            return "MM";

        default:
            return "Inconnue";
    }
}


/* =========================================
   Selection des algorithmes
   ========================================= */

int algorithme_selectionne(const Algorithme *algo)
{
    if (strcmp(ALGO_SELECTION, "all") == 0) {

        return 1;
    }

    if (strcmp(ALGO_SELECTION, "mv") == 0) {

        return algo->operation == MV;
    }

    if (strcmp(ALGO_SELECTION, "vm") == 0) {

        return algo->operation == VM;
    }

    if (strcmp(ALGO_SELECTION, "mm") == 0) {

        return algo->operation == MM;
    }

    return strcmp(
        ALGO_SELECTION,
        algo->identifiant
    ) == 0;
}


size_t nombre_algorithmes_selectionnes(void)
{
    size_t nombre = 0;

    for (size_t i = 0; i < taille_catalogue; i++) {

        if (algorithme_selectionne(&catalogue[i])) {

            nombre++;
        }
    }

    return nombre;
}


/* =========================================
   Affichage du catalogue
   ========================================= */

void afficher_catalogue(void)
{
    printf("\n=== CATALOGUE DES ALGORITHMES ===\n");

    for (size_t i = 0; i < taille_catalogue; i++) {

        const Algorithme *algo = &catalogue[i];

        printf(
            "%-15s | %-3s | %s %s\n",
            algo->identifiant,
            nom_operation(algo->operation),
            algo->description,
            algorithme_selectionne(algo)
                ? "[Selectionne]"
                : ""
        );
    }

    printf("\nAlgorithmes disponibles : %zu\n",
           taille_catalogue);

    printf("Algorithmes selectionnes : %zu\n",
           nombre_algorithmes_selectionnes());
}