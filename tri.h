#ifndef tri_h
#define tri_h
#include "types_dechets.h"
#include "gestion_apports.h"


#define TRI_EFFECTUE           0
#define APPORT_INVALIDE        -1
#define APPORT_DEJA_TRIE       -2
#define QUANTITE_REJETEE_INVALIDE  -3
#define MEMOIRE_INSUFFISANTE   -4
#define TYPE_INVALIDE          -5
#define PRIORITE_INVALIDE      -6

typedef struct fichetri
{
    int id;
    int idApport;
    int idType;
    float quantiteEntree;     /* quantité initiale entrée pour être triée */
    float quantiteTriee;      /* partie valable pour le tri: elle devient un lot */
    float quantiteRejetee;    /* partie refusée:ne peut pas etre triée */
    struct fichetri *suivant;
} fichetri;

int effectuerTri(Apport *apport, float quantiteRejetee, Noeud_dechet *listeTypes);
void resultat_tri(int code_retour);

void apport_en_attente_de_tri(Apport *apport);
void afficher_historique_tri();
void sauvegarder_historique_tri(const char *nom_fichier);
void tri_effectue_par_type(Noeud_dechet *listeTypes);

float totalentree();
float totalTrie();
float totalRejete();
float totalentreeParType(int idType);
float totalTrieParType(int idType);
float totalRejeteParType(int idType);
float total_entreParpriorite(int priorite,Noeud_dechet *listetypes);

void saisir_apport_a_trier(Apport *apport, Noeud_dechet *listeTypes);
void Menu_du_tri(Apport *apport, Noeud_dechet *listeTypes);
void liberer_liste_tri();

#endif