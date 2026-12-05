#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gestion_apports.h"

int genererIdApport(Apport *A)
{
    int maxId = 0;
    Apport *courant = A;
    while (courant != NULL)
    {
        if (courant->id > maxId)
        {
            maxId = courant->id;
        }
        courant = courant->suivant;
    }
    return maxId + 1;
}

Apport *ajout_tete_apport(Apport a, Apport *A)
{
    Apport *p = (Apport *)malloc(sizeof(Apport));
    if (p == NULL)
    {
        printf("Erreur : allocation memoire impossible pour l'apport.\n");
        return A;
    }
    p->id = a.id;
    p->idtype = a.idtype;
    p->quantitekg = a.quantitekg;
    strcpy(p->date, a.date);
    p->trie = a.trie;
    p->suivant = A;
    return p;
}

int traiterApportNoeud(listetypes noeudType, Apport **A, float quantitekg, char dateapport[])
{
    float taux;

    if (noeudType == NULL)
    {
        printf("Erreur : type de dechet introuvable.\n");
        return 0;
    }

    if (noeudType->val.actif != 1)
    {
        printf("Erreur : le type de dechet '%s' est archive.\n", noeudType->val.nom);
        return 0;
    }

    if (quantitekg <= 0.0f)
    {
        printf("Erreur : la quantite apportee doit etre superieure a 0.\n");
        return 0;
    }

    if (noeudType->val.poidsmaxkg > 0.0f &&
        (noeudType->val.stockactuelkg + quantitekg) > noeudType->val.poidsmaxkg)
    {
        printf("Refus : l'apport (%.2f kg) depasse la capacite max (%.2f kg) de '%s'.\n",
               quantitekg, noeudType->val.poidsmaxkg, noeudType->val.nom);
        return 0;
    }

    /* Mise a jour du stock du type de dechet */
    noeudType->val.stockactuelkg += quantitekg;

    /* Creation et ajout en tete dans la liste des apports */
    Apport nouvelApport;
    nouvelApport.id = genererIdApport(*A);
    nouvelApport.idtype = noeudType->val.id;
    nouvelApport.quantitekg = quantitekg;
    strncpy(nouvelApport.date, dateapport, sizeof(nouvelApport.date) - 1);
    nouvelApport.date[sizeof(nouvelApport.date) - 1] = '\0';
    nouvelApport.trie = 0;
    nouvelApport.suivant = NULL;

    *A = ajout_tete_apport(nouvelApport, *A);

    printf("Apport #%d enregistre : +%.2f kg sur %s (%s), date %s.\n",
           nouvelApport.id,
           nouvelApport.quantitekg,
           noeudType->val.nom,
           noeudType->val.code,
           nouvelApport.date);

    if (noeudType->val.danger == 1)
    {
        printf("Attention : dechet classe DANGEREUX.\n");
    }

    if (noeudType->val.poidsmaxkg > 0.0f)
    {
        taux = (noeudType->val.stockactuelkg / noeudType->val.poidsmaxkg) * 100.0f;
        if (taux >= 80.0f)
        {
            printf("ALERTE STOCK : '%s' a atteint %.1f%% de sa capacite maximale.\n",
                   noeudType->val.nom, taux);
        }
    }
    return 1;
}

int enregistrerApportParId(listetypes L, Apport **A, int idType, float quantitekg, char dateapport[])
{
    listetypes noeudType = rechercherTypeParId(L, idType);
    return traiterApportNoeud(noeudType, A, quantitekg, dateapport);
}

int enregistrerApportParCode(listetypes L, Apport **A, char codeType[], float quantitekg, char dateapport[])
{
    listetypes noeudType = rechercherTypeParCode(L, codeType);
    return traiterApportNoeud(noeudType, A, quantitekg, dateapport);
}

void afficherApports(Apport *A)
{
    Apport *courant = A;
    if (courant == NULL)
    {
        printf("\nAucun apport enregistre.\n");
        return;
    }

    printf("\n-----------------------------------------------------------------\n");
    printf("ID_APP | ID_TYPE | QUANTITE(kg) | DATE       | ETAT TRI\n");
    printf("-----------------------------------------------------------------\n");
    while (courant != NULL)
    {
        printf("%-6d | %-7d | %-12.2f | %-10s | %s\n",
               courant->id,
               courant->idtype,
               courant->quantitekg,
               courant->date,
               courant->trie == 1 ? "Trie" : "Non trie");
        courant = courant->suivant;
    }
    printf("-----------------------------------------------------------------\n");
}

void afficherApportsParType(Apport *A, int idType)
{
    Apport *courant = A;
    int trouves = 0;

    printf("\n--- Apports pour le type ID %d ---\n", idType);
    while (courant != NULL)
    {
        if (courant->idtype == idType)
        {
            printf("Apport #%d | Quantite: %.2f kg | Date: %s | Etat: %s\n",
                   courant->id,
                   courant->quantitekg,
                   courant->date,
                   courant->trie == 1 ? "Trie" : "Non trie");
            trouves++;
        }
        courant = courant->suivant;
    }

    if (trouves == 0)
    {
        printf("Aucun apport trouve pour ce type de dechet.\n");
    }
}

float calculerTotalApportsKg(Apport *A)
{
    float total = 0.0f;
    Apport *courant = A;
    while (courant != NULL)
    {
        total += courant->quantitekg;
        courant = courant->suivant;
    }
    return total;
}

float calculerValeurStockActuel(listetypes L)
{
    float valeurTotale = 0.0f;
    listetypes courant = L;
    while (courant != NULL)
    {
        if (courant->val.actif == 1)
        {
            valeurTotale += courant->val.stockactuelkg * courant->val.prixvalorisationkg;
        }
        courant = courant->suivant;
    }
    return valeurTotale;
}

void sauvegarderApports(Apport *A, char nomFichier[])
{
    FILE *f = fopen(nomFichier, "w");
    Apport *courant = A;

    if (f == NULL)
    {
        printf("Erreur : impossible d'ouvrir le fichier '%s' en ecriture.\n", nomFichier);
        return;
    }

    while (courant != NULL)
    {
        fprintf(f, "%d;%d;%.2f;%s;%d\n",
                courant->id,
                courant->idtype,
                courant->quantitekg,
                courant->date,
                courant->trie);
        courant = courant->suivant;
    }

    fclose(f);
    printf("Apports sauvegardes dans '%s'.\n", nomFichier);
}

Apport *chargerApports(char nomFichier[])
{
    FILE *f = fopen(nomFichier, "r");
    Apport *A = NULL;
    Apport temp;

    if (f == NULL)
    {
        return NULL;
    }

    while (fscanf(f, "%d;%d;%f;%10[^;];%d\n",
                  &temp.id,
                  &temp.idtype,
                  &temp.quantitekg,
                  temp.date,
                  &temp.trie) == 5)
    {
        temp.date[10] = '\0';
        temp.suivant = NULL;
        A = ajout_tete_apport(temp, A);
    }

    fclose(f);
    return A;
}

void libererListeApports(Apport *A)
{
    Apport *temp;
    while (A != NULL)
    {
        temp = A;
        A = A->suivant;
        free(temp);
    }
}
Apport *rechercherApportParId(Apport *A, int id)
{
    Apport *courant = A;
    while (courant != NULL)
    {
        if (courant->id == id)
        {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

void menuGestionApports(listetypes L, Apport **A, char nomFichier[])
{
    int choix, idType;
    float quantite;
    char date[11];
    char code[15];

    do
    {
        printf("\n=== GESTION DES APPORTS ===\n");
        printf("1. Enregistrer un apport (par ID)\n");
        printf("2. Enregistrer un apport (par code)\n");
        printf("3. Afficher tous les apports\n");
        printf("4. Afficher les apports d'un type\n");
        printf("5. Total kg apportes et valeur du stock actif\n");
        printf("6. Sauvegarder les apports\n");
        printf("0. Retour\n");
        printf("Choix : ");
        if (scanf("%d", &choix) != 1)
        {
            while (getchar() != '\n')
                ; // vider le tampon d'entrée
            choix = -1;
        }

        switch (choix)
        {
        case 1:
            printf("ID du type de dechet : ");
            scanf("%d", &idType);
            printf("Quantite (kg) : ");
            scanf("%f", &quantite);
            printf("Date (AAAA-MM-JJ) : ");
            scanf("%10s", date);
            enregistrerApportParId(L, A, idType, quantite, date);
            break;
        case 2:
            printf("Code du type de dechet : ");
            scanf("%14s", code);
            printf("Quantite (kg) : ");
            scanf("%f", &quantite);
            printf("Date (AAAA-MM-JJ) : ");
            scanf("%10s", date);
            enregistrerApportParCode(L, A, code, quantite, date);
            break;
        case 3:
            afficherApports(*A);
            break;
        case 4:
            printf("ID du type de dechet : ");
            scanf("%d", &idType);
            afficherApportsParType(*A, idType);
            break;
        case 5:
            printf("Total apporte : %.2f kg\n", calculerTotalApportsKg(*A));
            printf("Valeur estimee du stock actif : %.2f\n", calculerValeurStockActuel(L));
            break;
        case 6:
            sauvegarderApports(*A, nomFichier);
            break;
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
}