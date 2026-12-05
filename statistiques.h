#ifndef STATISTIQUES_H
#define STATISTIQUES_H
#include <stdio.h>
#include "types_dechets.h"
typedef struct matiere{
    char nom[30];
    float pourcentage;
} matiere;
/* f = fichier deja ouvert par l'appelant (ex. "stat.txt") ; peut etre NULL */
float pourcentage_recycle(FILE* f);
float pourcentage_rejete(FILE* f);
void pourcentage_matiere(FILE* f);
void pourcentage_dangerosite(FILE* f, listetypes L);
float pourcentage_trie(FILE* f);
#endif