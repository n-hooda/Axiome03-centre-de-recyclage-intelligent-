#ifndef expedition_h
#define expedition_h
#include "types_dechets.h"

#define cap_max_camion 1000.0 

typedef struct colis_dechet{
    int idcolis;
    int idtype;
    float quantitekg;
    struct colis_dechet *suivant;
}colis_dechet;

typedef struct expedition{
     int idVoyage;
    int idType;
    float quantitekg;
    float prix;               /* quantite x prixvalorisationkg du type */
    struct expedition *suivant;
}expedition;

#define CHARGEMENT_VALIDE 0
#define QUANTITE_INVALIDE -1
#define TYPE_INTROUVABLE -2
#define STOCK_INSUFFISANT -3
#define CAMION_PLEIN -4
#define MEMPORE_INSUFFISANTE -5

#define DEPART_VALIDE 0
#define CAMION_VIDE -1
#define ERREUR_MEMOIRE -2

int empiler_colis(int idtype,float quantitekg);
int depiler_colis(int *idtype,float *quantitekg);
int colis_sommet(int *idtype,float *quantitekg);

float quantite_charge_dans_camion();
float quantite_charge_par_type(int idtype);
float quantite_expedie_par_type(int idtype);
float quantite_disponible(int idtype);
float total_prix();

int charger_colis_dans_camion(listetypes L,int idtype,float quantitekg);
int retirer_colis();
void afficher_charge_colis();
int depart_colis(listetypes L);
void afficher_historique_expedition();

void liberer_colis();
void liberer_historique_expedition();

void menuExpedition(listetypes L);

#endif