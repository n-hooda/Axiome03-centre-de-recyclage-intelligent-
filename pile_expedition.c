#include <stdlib.h>
#include <stdio.h>
#include "pile_expedition.h"
#include "file_lots.h"
#include "types_dechets.h"

#define tolerance 0.001


colis_dechet *sommetcamion=NULL;
int prochainidcolis=1;

expedition *liste_historique_expedition = NULL;
int prochainIdVoyage = 1;


int empiler_colis(int idtype,float quantitekg){
    colis_dechet *nouveaucolis;
    nouveaucolis=(colis_dechet*)malloc(sizeof(colis_dechet));
    if (nouveaucolis==NULL){
        return 0;
    }
    nouveaucolis->idcolis=prochainidcolis;
    prochainidcolis++;
    nouveaucolis->idtype=idtype;
    nouveaucolis->quantitekg=quantitekg;
    nouveaucolis->suivant=sommetcamion;
    sommetcamion=nouveaucolis;
    return 1;
}

int depiler_colis(int *idtype,float *quantitekg){
    colis_dechet *colis_courant;
    if (sommetcamion==NULL){
        return 0;
    }
    colis_courant=sommetcamion;
    *idtype=colis_courant->idtype;
    *quantitekg=colis_courant->quantitekg;
    sommetcamion=sommetcamion->suivant;
    free(colis_courant);
    return 1;

}

int colis_sommet(int *idtype,float *quantitekg){
    if (sommetcamion==NULL){
        return 0;
    }
    *idtype=sommetcamion->idtype;
    *quantitekg=sommetcamion->quantitekg;
    return 1;
}

float quantite_charge_dans_camion(){
    colis_dechet *c;
    float total;

    total = 0;
    c = sommetcamion;
    while (c != NULL)
    {
        total = total + c->quantitekg;
        c = c->suivant;
    }
    return total;
}

float quantite_charge_par_type(int idtype){
    colis_dechet *c;
    float total;

    total = 0;
    c = sommetcamion;
    while (c != NULL)
    {
        if (c->idtype == idtype)
            total = total + c->quantitekg;
        c = c->suivant;
    }
    return total;
}

float quantite_expedie_par_type(int idtype){
    expedition *e;
    float total;

    total = 0;
    e = liste_historique_expedition;
    while (e != NULL)
    {
        if (e->idType == idtype)
            total = total + e->quantitekg;
        e = e->suivant;
    }
    return total;
}

float quantite_disponible(int idtype){
    return (total_quantite_par_type(idtype)-quantite_expedie_par_type(idtype)-quantite_charge_par_type(idtype));
}

float total_prix(){
    expedition *e;
    float total;

    total = 0;
    e =liste_historique_expedition;
    while (e != NULL)
    {
        total = total + e->prix;
        e = e->suivant;
    }
    return total;
}

int charger_colis_dans_camion(listetypes L,int idtype,float quantitekg){
    if (quantitekg <= 0)
        return QUANTITE_INVALIDE;
    if (rechercherTypeParId(L, idtype) == NULL)
        return TYPE_INTROUVABLE;
    if (quantitekg > quantite_disponible(idtype) + tolerance)
        return STOCK_INSUFFISANT;
    if (quantite_charge_dans_camion() + quantitekg > cap_max_camion + tolerance)
        return CAMION_PLEIN;
    if (empiler_colis(idtype, quantitekg) == 0)
        return MEMPORE_INSUFFISANTE;
    return CHARGEMENT_VALIDE;
}

int retirer_colis(){
    int idtype;
    float quantitekg;
    return depiler_colis(&idtype,&quantitekg);
}

void afficher_charge_colis(){
    colis_dechet *c;
    int idtype;
    float quantitekg;
    float charge;

    if (colis_sommet(&idtype,&quantitekg) == 0)
    {
        printf("\nLe camion est vide.\n");
        return;
    }
    printf("\n--- CHARGEMENT DE CAMION ---\n");
    c = sommetcamion;
    while (c != NULL)
    {
        printf("Colis %d | type %d | %.2f kg\n", c->idcolis, c->idtype, c->quantitekg);
        c = c->suivant;
    }
    charge =quantite_charge_dans_camion();
    printf("Charge : %.2f kg sur %.2f kg (reste %.2f kg)\n",charge, cap_max_camion,cap_max_camion - charge);
}

int depart_colis(listetypes L){

    expedition *e;
    int idType;
    float quantiteKg;
    listetypes l;
    int nb;

    if (sommetcamion == NULL)
        return CAMION_VIDE;

    nb = 0;
    printf("\n--- Voyage %d : dechargement ---\n", prochainIdVoyage);
    while (sommetcamion != NULL)
    {
        /* Reserver la memoire AVANT de depiler : si ça échoue, le colis reste dans le camion */
        e = (expedition*) malloc(sizeof(expedition));
        if (e == NULL)
        {
            if (nb > 0){
                prochainIdVoyage++;
            }
            return ERREUR_MEMOIRE;
        }

        depiler_colis(&idType, &quantiteKg);

        l= rechercherTypeParId(L, idType);
        e->idVoyage = prochainIdVoyage;
        e->idType = idType;
        e->quantitekg = quantiteKg;
        if (l== NULL){
            e->prix = 0;
        }             
        else{
            e->prix = e->quantitekg * l->val.prixvalorisationkg;
            l->val.stockactuelkg = l->val.stockactuelkg - e->quantitekg;
        }
        e->suivant = liste_historique_expedition;   
        liste_historique_expedition= e;

        printf("Livre : type %d | %.2f kg | recette %.2f DT\n", idType, quantiteKg, e->prix);
        nb++;
    }
    prochainIdVoyage++;
    return DEPART_VALIDE;
}

void afficher_historique_expedition(){

    expedition *e;

    printf("\n--- Historique des expeditions---\n");
    if (liste_historique_expedition == NULL)
    {
        printf("Aucune expedition.\n");
        return;
    }
    e = liste_historique_expedition;
    while (e != NULL)
    {
        printf("Voyage %d | type %d | %.2f kg | recette %.2f DT\n",e->idVoyage, e->idType, e->quantitekg, e->prix);
        e = e->suivant;
    }
    printf("Recettes totales : %.2f DT\n",total_prix());
}

void liberer_colis(){
    colis_dechet *courant;

    while (sommetcamion != NULL)
    {
        courant = sommetcamion;
        sommetcamion = sommetcamion->suivant;
        free(courant);
    }
}

void liberer_historique_expedition(){
    expedition *courant;
    expedition *suivant;

    courant =liste_historique_expedition;
    while (courant != NULL)
    {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    liste_historique_expedition = NULL;

}


void afficher_Resultat_Chargement(int code)
{
    switch (code)
    {
        case CHARGEMENT_VALIDE:
            printf("Colis chargé.\n"); 
            break;
        case TYPE_INTROUVABLE:
            printf("Erreur : type de dechet introuvable.\n"); 
            break;
        case QUANTITE_INVALIDE:
            printf("Erreur : la quantite doit etre positive.\n"); 
            break;
        case STOCK_INSUFFISANT:
            printf("Erreur : quantite superieure a ce qui est disponible.\n"); 
            break;
        case CAMION_PLEIN:
            printf("Erreur : le camion n'a pas assez de place.\n"); 
            break;
        case MEMPORE_INSUFFISANTE:
            printf("Erreur : memoire insuffisante.\n"); 
            break;
        default:
            printf("erreur inconnue lors de chargement. \n");
    }
}

void menuExpedition(listetypes L)
{
    int choix;
    int idtype;
    int code;
    float quantite;

    do
    {
        printf("\n=== EXPEDITION DES MATIERES ===\n");
        printf("1. Charger un colis\n");
        printf("2. Annuler le dernier chargement\n");
        printf("3. Afficher le chargement\n");
        printf("4. Depart du camion\n");
        printf("5. Historique et recettes\n");
        printf("6. Quantite disponible d'un type\n");
        printf("0. Retour\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                afficherTypesDechets(L, 0);
                printf("Numero du type : ");
                scanf("%d", &idtype);
                printf("Disponible : %.2f kg\n", quantite_disponible(idtype));
                printf("Quantite a charger (kg) : ");
                scanf("%f", &quantite);
                code = charger_colis_dans_camion(L, idtype, quantite);
                afficher_Resultat_Chargement(code);
                break;
            case 2:
                if (retirer_colis() == 1){
                    printf("Dernier chargement annule.\n");
                }
                else{
                    printf("Le camion est vide.\n");
                }
                break;
            case 3: afficher_charge_colis();
                    break;
            case 4:
                code = depart_colis(L);
                if (code == CAMION_VIDE){
                    printf("Le camion est vide : rien a expedier.\n");
                }
                else if (code == DEPART_VALIDE){
                    printf("Le camion est parti.\n");
                }
                else{
                    printf("Erreur : memoire insuffisante, le depart est interrompu.\n");
                }
                break;
            case 5: afficher_historique_expedition(); 
                    break;
            case 6:
                printf("Numero du type : ");
                scanf("%d", &idtype);
                printf("Disponible : %.2f kg\n", quantite_disponible(idtype));
                break;
            case 0: 
                break;
            default: 
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}