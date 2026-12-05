#ifndef GESTION_APPORTS_H
#define GESTION_APPORTS_H

#include "types_dechets.h"

typedef struct Apport
{
    int id;
    int idtype;
    float quantitekg;
    char date[11]; /* exemple : 2026-11-27 */
    int trie;      /* 0 = pas encore trie, 1 = deja trie */
    struct Apport *suivant;
} Apport;

/* Prototypes sans typedef listeapports */
int genererIdApport(Apport *A);
Apport *ajout_tete_apport(Apport a, Apport *A);
int traiterApportNoeud(listetypes noeudType, Apport **A, float quantitekg, char dateapport[]);
int enregistrerApportParId(listetypes L, Apport **A, int idType, float quantitekg, char dateApport[]);
int enregistrerApportParCode(listetypes L, Apport **A, char codeType[], float quantitekg, char dateApport[]);
void afficherApports(Apport *A);
void afficherApportsParType(Apport *A, int idType);
float calculerTotalApportsKg(Apport *A);
float calculerValeurStockActuel(listetypes L);
void sauvegarderApports(Apport *A, char nomFichier[]);
Apport *chargerApports(char nomFichier[]);
void libererListeApports(Apport *A);
Apport *rechercherApportParId(Apport *A, int id);
void menuGestionApports(listetypes L, Apport **A, char nomFichier[]);

#endif