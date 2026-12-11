#include <stdio.h>
#include <string.h>

#include "catalogue.h"
#include "algorithmes.h"
#include "config.h"
#if ENABLE_AVX512
#include "simd_avx512.h"
#endif
#if ENABLE_OPENMP_SIMD
#include "simd_openmp.h"
#endif


/* =========================================
   GENERATION DES ADAPTATEURS
   ========================================= */

#define ADAPTATEUR_MV(nom, fonction)       \
    static void nom(Donnees *d)           \
    {                                    \
        fonction(d->A,                   \
                 d->v,                   \
                 d->res_vecteur);         \
    }

#define ADAPTATEUR_VM(nom, fonction)       \
    static void nom(Donnees *d)           \
    {                                    \
        fonction(d->v,                   \
                 d->A,                   \
                 d->res_vecteur);         \
    }

#define ADAPTATEUR_MM(nom, fonction)       \
    static void nom(Donnees *d)           \
    {                                    \
        fonction(d->A,                   \
                 d->B,                   \
                 d->res_matrice);         \
    }


/* =========================================
   ADAPTATEURS NAIFS
   ========================================= */

ADAPTATEUR_MV(adapter_mv_naif, produit_matrice_vecteur)
ADAPTATEUR_VM(adapter_vm_naif, produit_vecteur_matrice)
ADAPTATEUR_MM(adapter_mm_naif, produit_matrice_matrice)


/* =========================================
   ADAPTATEURS MATRICE-VECTEUR
   ========================================= */

ADAPTATEUR_MV(adapter_mv_ji, mv_ji)
ADAPTATEUR_MV(adapter_mv_acc, mv_accumulateur)


/* =========================================
   ADAPTATEURS VECTEUR-MATRICE
   ========================================= */

ADAPTATEUR_VM(adapter_vm_ji, vm_ji)
ADAPTATEUR_VM(adapter_vm_acc, vm_accumulateur)
ADAPTATEUR_VM(adapter_vm_trans, vm_transposee)


/* =========================================
   ADAPTATEURS MATRICE-MATRICE
   ========================================= */

ADAPTATEUR_MM(adapter_mm_ikj, mm_ikj)
ADAPTATEUR_MM(adapter_mm_jik, mm_jik)
ADAPTATEUR_MM(adapter_mm_jki, mm_jki)
ADAPTATEUR_MM(adapter_mm_kij, mm_kij)
ADAPTATEUR_MM(adapter_mm_kji, mm_kji)
ADAPTATEUR_MM(adapter_mm_acc, mm_accumulateur)
ADAPTATEUR_MM(adapter_mm_trans, mm_transposee)

/* =========================================
   ADAPTATEURS SIMD
   ========================================= */

#if ENABLE_AVX512

ADAPTATEUR_MV(adapter_mv_avx512, mv_avx512)

ADAPTATEUR_VM(adapter_vm_avx512, vm_avx512)

ADAPTATEUR_MM(adapter_mm_avx512, mm_avx512)

ADAPTATEUR_MM(adapter_mm_trans_avx512, mm_trans_avx512)

#endif

#if ENABLE_OPENMP_SIMD

ADAPTATEUR_MV(adapter_mv_omp, mv_omp)
ADAPTATEUR_VM(adapter_vm_omp, vm_omp)
ADAPTATEUR_MM(adapter_mm_omp, mm_omp)

#endif


/* =========================================
   CATALOGUE CENTRALISE
   ========================================= */

const Algorithme catalogue[] = {

    /* References naives : conserver en tete */

    {"mv_naif", "Matrice-vecteur IJ",
        MV, adapter_mv_naif},

    {"vm_naif", "Vecteur-matrice IJ",
        VM, adapter_vm_naif},

    {"mm_naif", "Matrice-matrice IJK",
        MM, adapter_mm_naif},


    /* Matrice-vecteur */

    {"mv_ji", "Matrice-vecteur JI",
        MV, adapter_mv_ji},

    {"mv_acc", "Matrice-vecteur accumulateur local",
        MV, adapter_mv_acc},


    /* Vecteur-matrice */

    {"vm_ji", "Vecteur-matrice JI",
        VM, adapter_vm_ji},

    {"vm_acc", "Vecteur-matrice accumulateur local",
        VM, adapter_vm_acc},

    {"vm_trans", "Vecteur-matrice transposition",
        VM, adapter_vm_trans},


    /* Matrice-matrice */

    {"mm_ikj", "Matrice-matrice IKJ",
        MM, adapter_mm_ikj},

    {"mm_jik", "Matrice-matrice JIK",
        MM, adapter_mm_jik},

    {"mm_jki", "Matrice-matrice JKI",
        MM, adapter_mm_jki},

    {"mm_kij", "Matrice-matrice KIJ",
        MM, adapter_mm_kij},

    {"mm_kji", "Matrice-matrice KJI",
        MM, adapter_mm_kji},

    {"mm_acc", "Matrice-matrice accumulateur local",
        MM, adapter_mm_acc},

    {"mm_trans", "Matrice-matrice transposition",
        MM, adapter_mm_trans},
    
    #if ENABLE_AVX512

    {
        "mv_avx512",
        "Matrice-vecteur AVX-512",
        MV,
        adapter_mv_avx512
    },

    {
        "vm_avx512",
        "Vecteur-matrice AVX-512",
        VM,
        adapter_vm_avx512
    },

    {
        "mm_avx512",
        "Matrice-matrice IKJ AVX-512",
        MM,
        adapter_mm_avx512
    },

    {
        "mm_trans_avx512",
        "Matrice-matrice transposee AVX-512",
        MM,
        adapter_mm_trans_avx512
    },

#endif,
#if ENABLE_OPENMP_SIMD

    {
        "mv_omp",
        "Matrice-vecteur OpenMP SIMD",
        MV,
        adapter_mv_omp
    },

    {
        "vm_omp",
        "Vecteur-matrice OpenMP SIMD",
        VM,
        adapter_vm_omp
    },

    {
        "mm_omp",
        "Matrice-matrice IKJ OpenMP SIMD",
        MM,
        adapter_mm_omp
    },

#endif
};


const size_t taille_catalogue =
    sizeof(catalogue) / sizeof(catalogue[0]);


/* =========================================
   IDENTIFICATION DES OPERATIONS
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
   SELECTION DES ALGORITHMES
   ========================================= */

static int algorithme_principal(const Algorithme *algo)
{
    const char *exclus[] = {
        "vm_acc",
        "mm_acc",
        "mm_jik",
        "mm_kij",
        "mm_jki",
        "mm_kji"
    };

    size_t nombre_exclus =
        sizeof(exclus) / sizeof(exclus[0]);

    for (size_t i = 0; i < nombre_exclus; i++)
    {
        if (strcmp(algo->identifiant, exclus[i]) == 0)
            return 0;
    }

    return 1;
}


int algorithme_selectionne(const Algorithme *algo)
{
    if (strcmp(ALGO_SELECTION, "all") == 0)
        return 1;

    if (strcmp(ALGO_SELECTION, "principal") == 0)
        return algorithme_principal(algo);

    if (strcmp(ALGO_SELECTION, "mv_principal") == 0)
        return algo->operation == MV
            && algorithme_principal(algo);

    if (strcmp(ALGO_SELECTION, "vm_principal") == 0)
        return algo->operation == VM
            && algorithme_principal(algo);

    if (strcmp(ALGO_SELECTION, "mm_principal") == 0)
        return algo->operation == MM
            && algorithme_principal(algo);

    if (strcmp(ALGO_SELECTION, "mv") == 0)
        return algo->operation == MV;

    if (strcmp(ALGO_SELECTION, "vm") == 0)
        return algo->operation == VM;

    if (strcmp(ALGO_SELECTION, "mm") == 0)
        return algo->operation == MM;

    return strcmp(ALGO_SELECTION,
                  algo->identifiant) == 0;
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
   AFFICHAGE DU CATALOGUE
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