#include <stdio.h>
#include <time.h>

#include "config.h"
#include "resultats.h"
#include "chronometrage.h"
#include "reference_benchmark.h"


#if CSV_ENABLED

static FILE *fichier = NULL;

static char date_campagne[32];


/* =========================================
   Ecriture d'une chaine au format CSV
   ========================================= */

static void ecrire_chaine(const char *texte)
{
    fputc('"', fichier);

    while (*texte != '\0') {

        if (*texte == '"') {

            fputc('"', fichier);
        }

        fputc(*texte, fichier);

        texte++;
    }

    fputc('"', fichier);
}

#endif


/* =========================================
   Ouverture du fichier
   ========================================= */

int ouvrir_resultats(void)
{
#if CSV_ENABLED

    fichier = fopen(CSV_PATH, "a+");

    if (fichier == NULL) {

        perror(CSV_PATH);

        return 0;
    }

    if (fseek(fichier, 0, SEEK_END) != 0) {

        fclose(fichier);

        fichier = NULL;

        return 0;
    }

    long taille = ftell(fichier);

    if (taille < 0) {

        fclose(fichier);

        fichier = NULL;

        return 0;
    }

    /* Ecriture de l'en-tete si fichier vide */

    if (taille == 0) {

        fprintf(
            fichier,
            "date;"
            "configuration;"
            "compilateur;"
            "version_compilateur;"
            "algorithme;"
            "operation;"
            "type;"
            "dimension;"
            "optimisation;"
            "options;"
            "chronometrage;"
            "reference;"
            "validation_samples;"
            "validation_seed;"
            "chauffage;"
            "repetitions;"
            "nombre_echantillons;"
            "graine;"
            "echantillon;"
            "minimum_tsc\n"
        );
    }

    time_t maintenant = time(NULL);

    struct tm *date = localtime(&maintenant);

    if (date == NULL ||
        strftime(
            date_campagne,
            sizeof(date_campagne),
            "%Y-%m-%dT%H:%M:%S",
            date
        ) == 0) {

        snprintf(
            date_campagne,
            sizeof(date_campagne),
            "inconnue"
        );
    }

    printf("\nExport CSV : %s\n", CSV_PATH);

    if (fflush(fichier) != 0) {

        fclose(fichier);

        fichier = NULL;

        return 0;
    }

#endif

    return 1;
}


/* =========================================
   Enregistrement d'un echantillon
   ========================================= */

int enregistrer_resultat(
    const Algorithme *algo,
    int echantillon,
    unsigned long long minimum)
{
#if CSV_ENABLED

    if (fichier == NULL) {

        return 0;
    }

    ecrire_chaine(date_campagne);

    fputc(';', fichier);

    ecrire_chaine(IDENTIFIANT_CONFIG);

    fputc(';', fichier);

    ecrire_chaine(NOM_COMPILATEUR);

    fputc(';', fichier);

    ecrire_chaine(__VERSION__);

    fputc(';', fichier);

    ecrire_chaine(algo->identifiant);

    fputc(';', fichier);

    ecrire_chaine(nom_operation(algo->operation));

    fputc(';', fichier);

    ecrire_chaine(NOM_TYPE);

    fprintf(fichier, ";%d;", MAT_DIM);

    ecrire_chaine(NOM_OPTIMISATION);

    fputc(';', fichier);

    ecrire_chaine(OPTIONS_SUPPLEMENTAIRES);

    fputc(';', fichier);

    ecrire_chaine(nom_chronometrage());

    fputc(';', fichier);

    ecrire_chaine(nom_mode_reference());

    fprintf(
        fichier,
        ";%d;%d;%d;%d;%d;%d;%d;%llu\n",
        VALIDATION_SAMPLES,
        VALIDATION_SEED,
        BENCH_WARMUP,
        BENCH_REPETITIONS,
        BENCH_SAMPLES,
        BENCH_SEED,
        echantillon,
        minimum
    );

    return fflush(fichier) == 0;

#else

    (void)algo;
    (void)echantillon;
    (void)minimum;

    return 1;

#endif
}


/* =========================================
   Fermeture du fichier
   ========================================= */

int fermer_resultats(void)
{
#if CSV_ENABLED

    if (fichier != NULL) {

        int succes = fclose(fichier) == 0;

        fichier = NULL;

        return succes;
    }

#endif

    return 1;
}