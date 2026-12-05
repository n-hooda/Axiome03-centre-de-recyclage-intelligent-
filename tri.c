#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tri.h"
#include "gestion_apports.h"
#include "types_dechets.h"
#include "file_lots.h"
#include "tracabilite.h"

fichetri *listeTri=NULL;
int prochainidTri=1;

/* Priorite d'un lot selon le type : dechet dangereux = urgent (2), sinon normal (1) */
int priorite_du_type(Noeud_dechet *t)
{
    if (t->val.danger == 1)
        return 2;
    return 1;
}

int effectuerTri(Apport *apport, float quantiteRejetee, Noeud_dechet *listetypes)
{
    fichetri *f;
    float quantiteTriee;
    Noeud_dechet *t_rech;
    lot lt;
    if (apport == NULL)
        return APPORT_INVALIDE;
    if (apport->trie == 1)
        return APPORT_DEJA_TRIE;
    if (quantiteRejetee < 0 || quantiteRejetee > apport->quantitekg)
        return QUANTITE_REJETEE_INVALIDE;
    t_rech = rechercherTypeParId(listetypes, apport->idtype);
    if (t_rech == NULL)
        return TYPE_INVALIDE;
    if (t_rech->val.danger != 0 && t_rech->val.danger != 1)
        return PRIORITE_INVALIDE;
    f = (fichetri*) malloc(sizeof(fichetri));
    if (f == NULL)
        return MEMOIRE_INSUFFISANTE;
    quantiteTriee = apport->quantitekg - quantiteRejetee;
    if (quantiteTriee > 0)
    {
        if (enfiler(apport->idtype, quantiteTriee, priorite_du_type(t_rech),apport->date,"") == 0)
        {
            free(f);
            return MEMOIRE_INSUFFISANTE;
        }
    }
    f->id = prochainidTri;
    prochainidTri++;
    f->idApport = apport->id;
    f->idType = apport->idtype;
    f->quantiteEntree = apport->quantitekg;
    f->quantiteTriee = quantiteTriee;
    f->quantiteRejetee = quantiteRejetee;
    f->suivant = listeTri;
    listeTri = f;
    apport->trie = 1;

    /* Journal de tracabilite : une ligne pour la partie triee, une pour la partie rejetee */
    lt.idlot = 0;
    strcpy(lt.dateEntree, apport->date);
    lt.dateEvacuation[0] = '\0';
    if (quantiteTriee > 0)
    {
        lt.idlot = dernier_id_lot();
        EnregistrerDechet(t_rech->val, &lt, "TRIE");
    }
    if (quantiteRejetee > 0)
    {
        lt.idlot = 0;
        EnregistrerDechet(t_rech->val, &lt, "REJETE");
    }
    return TRI_EFFECTUE;
}

void resultat_tri(int code_retour)
{
    switch (code_retour)
    {
        case TRI_EFFECTUE:
            printf("Tri effectué avec succès.\n");
            break;
        case APPORT_INVALIDE:
            printf("Erreur: Apport invalide.\n");
            break;
        case APPORT_DEJA_TRIE:
            printf("Erreur: Cet apport a déjà été trié.\n");
            break;
        case QUANTITE_REJETEE_INVALIDE:
            printf("Erreur: Quantité rejetée invalide.\n");
            break;
        case MEMOIRE_INSUFFISANTE:
            printf("Erreur: Mémoire insuffisante pour effectuer le tri.\n");
            break;
        case TYPE_INVALIDE:
            printf("Erreur: Type de déchet invalide.\n");
            break;
        case PRIORITE_INVALIDE:
            printf("Erreur: Priorité invalide pour le type de déchet.\n");
            break;
        default:
            printf("Erreur inconnue lors du tri.\n");
    }
}

void apport_en_attente_de_tri(Apport *apport){
    Apport *a= apport;
    int compteur=0;
    printf("\n Apports en attente de tri:\n");
    while (a != NULL)
    {
        if (a->trie == 0)
        {
            printf("Apport %d de type %d de quantité %.2f kg mis au centre dés %s\n",a->id, a->idtype, a->quantitekg, a->date);
            compteur++;
        }
        a = a->suivant;
    }
    if (compteur == 0){
        printf("Aucun apport à trier.\n");}
}

void afficher_historique_tri()
{
    int nb_tri = 0;
    fichetri *f = listeTri;
    if (f == NULL)
    {
        printf("Aucun tri effectué.\n");
        return;
    }
    printf("\nHistorique des tris:\n");
    while (f != NULL)
    {
        nb_tri++;
        printf("Tri %d: Apport %d, Type %d, Quantité entrée %.2f kg, Quantité triée %.2f kg, Quantité rejetée %.2f kg\n",
               f->id, f->idApport, f->idType, f->quantiteEntree, f->quantiteTriee, f->quantiteRejetee);
        f = f->suivant;
    }
    printf("Nombre total de tris effectués: %d\n", nb_tri);
}
void sauvegarder_historique_tri(const char *nom_fichier)
{
    FILE *fichier = fopen(nom_fichier, "w");
    if (fichier == NULL)
    {
        printf("Erreur lors de l'ouverture du fichier %s pour l'écriture.\n", nom_fichier);
        return;
    }
    fichetri *f = listeTri;
    while (f != NULL)
    {
        fprintf(fichier, "%d,%d,%d,%.2f,%.2f,%.2f\n",
                f->id, f->idApport, f->idType, f->quantiteEntree, f->quantiteTriee, f->quantiteRejetee);
        f = f->suivant;
    }
    fclose(fichier);
    printf("Historique des tris sauvegardé dans le fichier %s.\n", nom_fichier);
}
void tri_effectue_par_type(Noeud_dechet *listetypes)
{
    fichetri *f = listeTri;
    if (f == NULL)
    {
        printf("Aucun tri effectué.\n");
        return;
    }
    if (listetypes == NULL)
    {
        printf("Aucun type de déchet disponible.\n");
        return;
    }
    printf("\nHistorique des tris par type de déchet:\n");
    while (f != NULL)
    {Noeud_dechet *courantType = listetypes;

    while (courantType != NULL)
    {
        if (courantType->val.id == f->idType)
        {
            printf("Tri %d: Apport %d, Type %s, Quantité entrée %.2f kg, Quantité triée %.2f kg, Quantité rejetée %.2f kg\n",
                   f->id, f->idApport, courantType->val.nom, f->quantiteEntree, f->quantiteTriee, f->quantiteRejetee);
            break;
        }
        courantType = courantType->suivant;
    }
        f = f->suivant;
    }
        
}

float totalentree()
{
    float total_entre= 0.0;
    fichetri *f = listeTri;
    while (f != NULL)
    {
        total_entre += f->quantiteEntree;
        f = f->suivant;
    }
    return total_entre;
}

float totalTrie()
{
    float total_trie= 0.0;
    fichetri *f = listeTri;
    while (f != NULL)
    {
        total_trie += f->quantiteTriee;
        f = f->suivant;
    }
    return total_trie;
}

float totalRejete()
{
    float total = 0.0;
    fichetri *f = listeTri;
    while (f != NULL)
    {
        total += f->quantiteRejetee;
        f = f->suivant;
    }
    return total;
}
float totalentreeParType(int idType)
{
    float total = 0.0;
    fichetri *f = listeTri;
    while (f != NULL)
    {
        if (f->idType == idType)
        {
            total += f->quantiteEntree;
        }
        f = f->suivant;
    }
    return total;
}

float totalRejeteParType(int idType)
{
    float total = 0.0;
    fichetri *f = listeTri;
    while (f != NULL)
    {
        if (f->idType == idType)
        {
            total += f->quantiteRejetee;
        }
        f = f->suivant;
    }
    return total;
}

float totalTrieParType(int idType)
{
    float total = 0.0;
    fichetri *f = listeTri;
    while (f != NULL)
    {
        if (f->idType == idType)
        {
            total += f->quantiteTriee;
        }
        f = f->suivant;
    }
    return total;
}
float total_entreParpriorite(int priorite ,Noeud_dechet *listetypes)
{
    float total = 0.0;
    fichetri *f = listeTri;
    while (f != NULL)
    {
        Noeud_dechet *t_rech = rechercherTypeParId(listetypes, f->idType);
        if (t_rech != NULL && priorite_du_type(t_rech) == priorite)
        {
            total += f->quantiteEntree;
        }
        f = f->suivant;
    }
    return total;
}
void liberer_liste_tri()
{
    fichetri *f = listeTri;
    while (f != NULL)
    {
        fichetri *temp = f;
        f = f->suivant;
        free(temp);
    }
    listeTri = NULL;
}


void saisir_apport_a_trier(Apport *apport, Noeud_dechet *listetypes)
{
    int id_apport;
    float quantiteRejetee;
    apport_en_attente_de_tri(apport);
    printf("saisir l'apport à trier ");
    scanf("%d", &id_apport);
    Apport *a = rechercherApportParId(apport, id_apport);
    if (a == NULL)
    {
        printf("Apport introuvable.\n");
        return;
    }
    if (a->trie == 1)
    {
        printf("Cet apport a déjà été trié.\n");
        return;
    }
    printf("la quantité entrée pour l'apport %d est %.2f :", a->id, a->quantitekg);
    printf("la quantité rejetée est:");
    scanf("%f", &quantiteRejetee);
    int code_retour = effectuerTri(a, quantiteRejetee,listetypes);
    resultat_tri(code_retour);   
}

void Menu_du_tri(Apport *apport, Noeud_dechet *listetypes)
{
    int choix;
    do
    {
        printf("\nMenu de tri:\n");
        printf("1. Saisir un apport à trier\n");
        printf("2. Afficher l'historique des tris\n");
        printf("3. Afficher le total des quantités rejetées\n");
        printf("4. Afficher l'historique des tris par type de déchet\n");
        printf("5. Quitter le menu de tri\n");
        printf("Choisissez une option: ");
        scanf("%d", &choix);
        switch (choix)
        {
            case 1:
                saisir_apport_a_trier(apport, listetypes);
                break;
            case 2:
                afficher_historique_tri();
                break;
            case 3:
                printf("Total des quantités rejetées: %.2f kg\n", totalRejete());
                break;
            case 4:
                tri_effectue_par_type(listetypes);
                break;
            case 5:
                printf("Quitter le menu de tri.\n");
                break;
            default:
                printf("Option invalide. Veuillez réessayer.\n");
        }
    } while (choix != 5);
}