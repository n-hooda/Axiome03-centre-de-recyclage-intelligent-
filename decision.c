#include <stdlib.h>
#include <stdio.h>
#include "decision.h"

Noeud_decision *racineDecision = NULL;

void copierTexte(char dest[], char source[])
{
    int i;

    i = 0;
    while (source[i] != '\0')
    {
        dest[i] = source[i];
        i++;
    }
    dest[i] = '\0';
}

Noeud_decision *creer_Noeud_decision(char texte[], int estFeuille)
{
    Noeud_decision *n;

    n = (Noeud_decision *)malloc(sizeof(Noeud_decision));
    if (n == NULL)
        return NULL;
    copierTexte(n->texte, texte);
    n->estfeuille = estFeuille;
    n->quantitekg = 0;
    n->left = NULL;
    n->right = NULL;
    return n;
}

void liberer_Noeuds(Noeud_decision *root)
{
    if (root != NULL)
    {
        liberer_Noeuds(root->left);
        liberer_Noeuds(root->right);
        free(root);
    }
}

void parcourir_Bilan_Filieres(Noeud_decision *root, float total)
{
    float part;

    if (root != NULL)
    {
        if (root->estfeuille == 1)
        {
            if (total > 0)
                part = (root->quantitekg / total) * 100;
            else
                part = 0;
            printf("%s : %.2f kg (part %.1f)\n", root->texte, root->quantitekg, part);
        }
        parcourir_Bilan_Filieres(root->left, total);
        parcourir_Bilan_Filieres(root->right, total);
    }
}

void parcourir_Structure_Arbre(Noeud_decision *root, int niveau, int branche)
{
    int i;

    if (root != NULL)
    {
        for (i = 0; i < niveau; i++)
            printf("    ");
        if (branche == 1)
            printf("non -> ");
        if (branche == 2)
            printf("oui -> ");
        if (root->estfeuille == 1)
            printf("[%s]\n", root->texte);
        else
            printf("%s\n", root->texte);
        /* OUI d'abord, pour lire l'arbre comme sur le schema */
        parcourir_Structure_Arbre(root->right, niveau + 1, 2);
        parcourir_Structure_Arbre(root->left, niveau + 1, 1);
    }
}

int hauteurNoeud(Noeud_decision *root)
{
    int hg;
    int hd;

    if (root == NULL)
        return 0;
    hg = hauteurNoeud(root->left);
    hd = hauteurNoeud(root->right);
    if (hg > hd)
        return hg + 1;
    else
        return hd + 1;
}

int compterFeuilles(Noeud_decision *root)
{
    if (root == NULL)
    {
        return 0;
    }
    if (root->estfeuille == 1)
    {
        return 1;
    }
    return compterFeuilles(root->left) + compterFeuilles(root->right);
}

float somme_Quantites_Feuilles(Noeud_decision *root)
{
    if (root == NULL)
    {
        return 0;
    }
    if (root->estfeuille == 1)
    {
        return root->quantitekg;
    }
    return somme_Quantites_Feuilles(root->left) + somme_Quantites_Feuilles(root->right);
}

void creer_Arbre_Decision()
{
    Noeud_decision *q1;
    Noeud_decision *q2;
    Noeud_decision *q3;
    Noeud_decision *q4;
    Noeud_decision *fDangereux;
    Noeud_decision *fCompostage;
    Noeud_decision *fRecyclage;
    Noeud_decision *fEnergie;
    Noeud_decision *fElimination;

    libererArbreDecision(); /* evite une fuite si on reconstruit l'arbre */

    /* 1. Creer tous les noeuds (4 questions, 5 filieres) */
    q1 = creer_Noeud_decision("Le dechet est-il dangereux ?", 0);
    q2 = creer_Noeud_decision("Le dechet est-il organique ?", 0);
    q3 = creer_Noeud_decision("Est-il propre et non melange ?", 0);
    q4 = creer_Noeud_decision("Peut-il etre brule pour produire de l'energie ?", 0);
    fDangereux = creer_Noeud_decision("Filiere speciale : dechets dangereux", 1);
    fCompostage = creer_Noeud_decision("Compostage", 1);
    fRecyclage = creer_Noeud_decision("Recyclage : revente de la matiere", 1);
    fEnergie = creer_Noeud_decision("Valorisation energetique", 1);
    fElimination = creer_Noeud_decision("Elimination : enfouissement", 1);

    /* 2. Si un seul malloc a echoue, on libere tout (free(NULL) ne fait rien) */
    if (q1 == NULL || q2 == NULL || q3 == NULL || q4 == NULL ||
        fDangereux == NULL || fCompostage == NULL || fRecyclage == NULL ||
        fEnergie == NULL || fElimination == NULL)
    {
        free(q1);
        free(q2);
        free(q3);
        free(q4);
        free(fDangereux);
        free(fCompostage);
        free(fRecyclage);
        free(fEnergie);
        free(fElimination);
        printf("Erreur : memoire insuffisante pour construire l'arbre.\n");
        return;
    }

    /* 3. Relier les noeuds : left = reponse NON, right = reponse OUI */
    q1->right = fDangereux;
    q1->left = q2;
    q2->right = fCompostage;
    q2->left = q3;
    q3->right = fRecyclage;
    q3->left = q4;
    q4->right = fEnergie;
    q4->left = fElimination;

    racineDecision = q1;
}

/* Descend dans l'arbre selon les reponses jusqu'a une feuille (boucle, sans recursivite) */
int orienter_Dechet(float quantiteKg)
{
    Noeud_decision *courant;
    int reponse;

    if (racineDecision == NULL || quantiteKg <= 0)
    {
        return 0;
    }

    courant = racineDecision;
    while (courant->estfeuille == 0)
    {
        do
        {
            printf("%s (1 = oui, 0 = non) : ", courant->texte);
            scanf("%d", &reponse);
        } while (reponse != 0 && reponse != 1);

        if (reponse == 1)
        {
            courant = courant->right;
        }
        else
        {
            courant = courant->left;
        }
    }

    courant->quantitekg = courant->quantitekg + quantiteKg;
    printf("-> Filiere choisie : %s\n", courant->texte);
    return 1;
}

void afficherBilanFilieres()
{
    float total;

    if (racineDecision == NULL)
    {
        printf("L'arbre n'est pas initialise.\n");
        return;
    }
    total = somme_Quantites_Feuilles(racineDecision);
    printf("\n--- Bilan par filiere (part en pourcentage) ---\n");
    parcourir_Bilan_Filieres(racineDecision, total);
    printf("Total oriente : %.2f kg\n", total);
}

void afficherArbreDecision()
{
    if (racineDecision == NULL)
    {
        printf("L'arbre n'est pas initialise.\n");
        return;
    }
    printf("\n--- Arbre de decision ---\n");
    parcourir_Structure_Arbre(racineDecision, 0, 0);
}

int hauteurArbreDecision()
{
    return hauteurNoeud(racineDecision);
}

int nombreFilieres()
{
    return compterFeuilles(racineDecision);
}

float quantiteTotaleOrientee()
{
    return somme_Quantites_Feuilles(racineDecision);
}

void libererArbreDecision()
{
    liberer_Noeuds(racineDecision);
    racineDecision = NULL;
}

void menuOrientation()
{
    int choix;
    float quantite;

    do
    {
        printf("\n=== ORIENTATION DES DECHETS ===\n");
        printf("1. Orienter un dechet\n");
        printf("2. Bilan par filiere\n");
        printf("3. Afficher l'arbre de decision\n");
        printf("4. Informations sur l'arbre\n");
        printf("0. Retour\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            do
            {
                printf("Quantite a orienter (kg) : ");
                scanf("%f", &quantite);
            } while (quantite <= 0);
            if (orienter_Dechet(quantite) == 0)
                printf("Erreur : l'arbre n'est pas initialise.\n");
            break;
        case 2:
            afficherBilanFilieres();
            break;
        case 3:
            afficherArbreDecision();
            break;
        case 4:
            printf("Nombre de filieres : %d\n", nombreFilieres());
            printf("Hauteur de l'arbre : %d niveaux (soit %d questions au maximum)\n",
                   hauteurArbreDecision(), hauteurArbreDecision() - 1);
            break;
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
}