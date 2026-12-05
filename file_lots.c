#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "file_lots.h"

file_lots tab_files[NB_PRIORITES];
int prochainidLot = 1;
lot_traite *listeLotsTraites = NULL;

void file_vide()
{
    int i;
    for (i = 0; i < NB_PRIORITES; i++)
    {
        tab_files[i].tete = NULL;
        tab_files[i].queue = NULL;
    }
}

int est_vide(int niveauPriorite)
{
    if (niveauPriorite < 1 || niveauPriorite > NB_PRIORITES)
    {
        printf("Niveau de priorité invalide.\n");
        return -1;
    }
    file_lots *file_selon_priorite = &tab_files[niveauPriorite - 1];
    if (file_selon_priorite->tete == NULL)
    {
        printf("la file de priorité %d est vide.\n", niveauPriorite);
        return 1;
    }
    else
    {
        printf("la file de priorité %d n'est pas vide.\n", niveauPriorite);
        return 0;
    }
}

int enfiler(int idType, float quantiteKg, int niveauPriorite,const char *dateEntree, const char *dateEvacuation)
{
    if (niveauPriorite < 1 || niveauPriorite > NB_PRIORITES)
        return 0;
    lot *nouveau = (lot*)malloc(sizeof(lot));
    if (nouveau == NULL)
    {
        return 0;
    }
    nouveau->idlot = prochainidLot;
    prochainidLot++;
    nouveau->idType = idType;
    nouveau->quantiteKg = quantiteKg;
    nouveau->niveauPriorite = niveauPriorite;
    strcpy(nouveau->dateEntree,dateEntree);
    strcpy(nouveau->dateEvacuation,dateEvacuation);
    nouveau->suivant = NULL;

    file_lots *file_selon_priorite = &tab_files[niveauPriorite - 1];
    if (file_selon_priorite->queue == NULL)
    {
        file_selon_priorite->tete = nouveau;
        file_selon_priorite->queue = nouveau;
    }
    else
    {
        file_selon_priorite->queue->suivant = nouveau;
        file_selon_priorite->queue = nouveau;
    }
    return 1;
}

int defiler(int *idType, float *quantiteKg)
{
    if (idType == NULL || quantiteKg == NULL)
        return 0;

    /* 1. Chercher la file la plus urgente non vide (de NB_PRIORITES - 1 jusqu'a 0) */
    int k = NB_PRIORITES - 1;
    while (k >= 0 && tab_files[k].tete == NULL)
    {
        k--;
    }

    /* Aucun lot dans aucune file */
    if (k < 0)
        return 0;

    /* 2. Retirer le premier lot de cette file urgente k */
    file_lots *file_selon_priorite = &tab_files[k];
    lot *lot_a_defiler = file_selon_priorite->tete;

    *idType = lot_a_defiler->idType;
    *quantiteKg = lot_a_defiler->quantiteKg;

    if (file_selon_priorite->tete == file_selon_priorite->queue)
    {
        file_selon_priorite->tete = NULL;
        file_selon_priorite->queue = NULL;
    }
    else
    {
        file_selon_priorite->tete = file_selon_priorite->tete->suivant;
    }

    free(lot_a_defiler);
    return 1;
}

lot *premier_lot(int niveauPriorite)
{
    if (niveauPriorite < 1 || niveauPriorite > NB_PRIORITES)
    {
        return NULL;
    }
    file_lots *file_selon_priorite = &tab_files[niveauPriorite - 1];
    return file_selon_priorite->tete;
}

void afficher_file_en_attente_de_traitement()
{
    lot *l;
    int i;
    if (premier_lot(1) == NULL && premier_lot(2) == NULL)
    {
        printf("Toutes les files sont vides.\n");
        return;
    }
    printf("\n=== FILES EN ATTENTE DE TRAITEMENT ===\n");
    printf("les lots sont affichés par ordre de priorité (priorité 2 en premier, puis priorité 1):\n");
    for (i = NB_PRIORITES - 1; i >= 0; i--)
    {
        l = premier_lot(i + 1);
        if (l != NULL)
        {
            printf("File de priorité %d:\n", i + 1);
            while (l != NULL)
            {
                printf("Lot ID: %d, Type ID: %d, Quantité: %.2f kg\n", l->idlot, l->idType, l->quantiteKg);
                l = l->suivant;
            }
        }
    }
}

int traiter_prochain_lot()
{
    lot_traite *l;
    lot *prochain;
    int idType;
    float quantiteKg;
    int k;

    /* 1. Trouver la file non vide la plus prioritaire */
    prochain = NULL;
    k = NB_PRIORITES;
    while (k >= 1 && prochain == NULL)
    {
        prochain = premier_lot(k);
        k--;
    }
    if (prochain == NULL)
        return TRAITEMENT_FILE_VIDE;

    /* 2. Reserver la memoire AVANT de defiler : si ca echoue, le lot reste en file */
    l = (lot_traite *)malloc(sizeof(lot_traite));
    if (l == NULL)
        return TRAITEMENT_MEMOIRE_INSUFFISANTE;

    /* 3. Lire l'id et la priorite AVANT defiler (defiler libere le lot) */
    l->idlot = prochain->idlot;
    l->niveauPriorite = prochain->niveauPriorite;

    defiler(&idType, &quantiteKg);
    l->idType = idType;
    l->quantiteKg = quantiteKg;
    l->suivant = listeLotsTraites; /* ajout en tete */
    listeLotsTraites = l;
    return TRAITEMENT_VALIDE;
}

void afficher_lots_traites()
{
    lot_traite *l = listeLotsTraites;
    if (l == NULL)
    {
        printf("Aucun lot n'a été traité jusqu'à présent.\n");
        return;
    }
    printf("\n=== LOTS TRAITES ===\n");
    while (l != NULL)
    {
        printf("Lot ID: %d, Type ID: %d, Quantité: %.2f kg\n", l->idlot, l->idType, l->quantiteKg);
        l = l->suivant;
    }
}

int total_lots_traites()
{
    int total = 0;
    lot_traite *l = listeLotsTraites;
    while (l != NULL)
    {
        total++;
        l = l->suivant;
    }
    return total;
}

float quantite_en_attente_de_traitement()
{
    float total = 0;
    int i;
    lot *l;
    for (i = NB_PRIORITES - 1; i >= 0; i--)
    {
        l = premier_lot(i + 1);
        while (l != NULL)
        {
            total += l->quantiteKg;
            l = l->suivant;
        }
    }
    return total;
}

float total_quantite_traitee()
{
    float total = 0;
    lot_traite *l = listeLotsTraites;
    while (l != NULL)
    {
        total += l->quantiteKg;
        l = l->suivant;
    }
    return total;
}

float total_quantite_par_type(int idType)
{
    float total = 0;
    lot_traite *l = listeLotsTraites;
    while (l != NULL)
    {
        if (l->idType == idType)
        {
            total += l->quantiteKg;
        }
        l = l->suivant;
    }
    return total;
}

void liberer_file_lots()
{
    int i;
    lot *l, *temp;
    for (i = 0; i < NB_PRIORITES; i++)
    {
        l = tab_files[i].tete;
        while (l != NULL)
        {
            temp = l;
            l = l->suivant;
            free(temp);
        }
        tab_files[i].tete = NULL;
        tab_files[i].queue = NULL;
    }
}

void liberer_lots_traites()
{
    lot_traite *l = listeLotsTraites;
    while (l != NULL)
    {
        lot_traite *temp = l;
        l = l->suivant;
        free(temp);
    }
    listeLotsTraites = NULL;
}

int dernier_id_lot()
{
    return prochainidLot - 1;
}

void liberer_toutes_les_files()
{
    liberer_file_lots();
    liberer_lots_traites();
}

void Menu_file_lots()
{
    int choix;
    int code;
    do
    {
        printf("\n=== MENU DE GESTION DES LOTS ===\n");
        printf("1. Afficher les files en attente de traitement\n");
        printf("2. Traiter le prochain lot\n");
        printf("3. Afficher les lots traités\n");
        printf("4. Afficher le total des lots traités\n");
        printf("5. Afficher la quantité totale en attente de traitement\n");
        printf("6. Afficher la quantité totale traitée\n");
        printf("7. Afficher la quantité totale traitée par type de déchet\n");
        printf("0. Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        switch (choix)
        {
        case 1:
            afficher_file_en_attente_de_traitement();
            break;
        case 2:
            code = traiter_prochain_lot();
            if (code == TRAITEMENT_VALIDE)
                printf("Le prochain lot a été traité.\n");
            else if (code == TRAITEMENT_FILE_VIDE)
                printf("Rien à traiter : les files sont vides.\n");
            else
                printf("Erreur : mémoire insuffisante.\n");
            break;
        case 3:
            afficher_lots_traites();
            break;
        case 4:
            printf("Total des lots traités: %d\n", total_lots_traites());
            break;
        case 5:
            printf("Quantité totale en attente de traitement: %.2f kg\n", quantite_en_attente_de_traitement());
            break;
        case 6:
            printf("Quantité totale traitée: %.2f kg\n", total_quantite_traitee());
            break;
        case 7:
        {
            int idType;
            printf("Saisir l'ID du type de déchet : ");
            scanf("%d", &idType);
            printf("Quantité totale traitée pour le type ID %d: %.2f kg\n", idType, total_quantite_par_type(idType));
            break;
        }
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
}