#ifndef TYPES_DECHETS_H
#define TYPES_DECHETS_H

#include <stdio.h>
#include <stdlib.h>

/* Definition de la structure TypeDechet */
typedef struct typedechet
{
    int id;
    char code[15];
    char nom[30];
    int danger; /* 0: non dangereux, 1: dangereux */
    float poidsmaxkg;
    float stockactuelkg;
    float prixvalorisationkg;
    int actif; /* 1: actif, 0: archive */
    int duree_procesus_recyclage_par_jours; /* durée du processus de recyclage en jours */
} typedechet;

/* Definition d'un noeud de la liste chainee */
typedef struct Noeud_dechet Noeud_dechet;
struct Noeud_dechet
{
    typedechet val;
    struct Noeud_dechet *suivant;
};

typedef Noeud_dechet *listetypes;

/* Prototypes des sous-programmes */
int comparerChaines(char ch1[], char ch2[]);
listetypes ajout_tete_type(typedechet e, listetypes L);
listetypes rechercherTypeParId(listetypes L, int id);
listetypes rechercherTypeParCode(listetypes L, char code[]);
listetypes ajouterTypeDechet(listetypes L);
void afficherTypesDechets(listetypes L, int uniquementAlertes);
void modifierTypeDechet(listetypes L);
listetypes supprimerOuArchiverType(listetypes L);
void sauvegarderTypes(listetypes L, char nomFichier[]);
listetypes chargerTypes(char nomFichier[]);
void libererListeTypes(listetypes L);
void menuGestionTypes(listetypes *L, char nomFichier[]);

#endif