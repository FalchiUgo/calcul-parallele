#ifndef CATALOGUE_H
#define CATALOGUE_H

#include <stddef.h>

#include "donnees.h"


/* Nature de l'operation mathematique */

typedef enum {

    MV,
    VM,
    MM

} Operation;


/* Type generique d'un pointeur de fonction */

typedef void (*FonctionAlgorithme)(Donnees *d);


/* Description d'un algorithme */

typedef struct {

    const char *identifiant;

    const char *description;

    Operation operation;

    FonctionAlgorithme fonction;

} Algorithme;


/* Interface du catalogue */

extern const Algorithme catalogue[];

extern const size_t taille_catalogue;


const char *nom_operation(Operation op);

int algorithme_selectionne(const Algorithme *algo);

size_t nombre_algorithmes_selectionnes(void);

void afficher_catalogue(void);

#endif