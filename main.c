#include <stdio.h>
#include "types_dechets.h"
#include "gestion_apports.h"
#include "file_lots.h"
#include "tri.h"
#include "pile_expedition.h"
#include "decision.h"
#include "tracabilite.h"
#include "statistiques.h"

/* ------------------------------------------------------------------ */
/*  Menu de la tracabilite                                             */
/* ------------------------------------------------------------------ */
void menuTracabilite(listetypes types)
{
    int choix;

    do
    {
        printf("\n=== TRACABILITE DES DECHETS ===\n");
        printf("1. Afficher le journal de tracabilite\n");
        printf("2. Afficher les dechets rejetes\n");
        printf("0. Retour\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1: affichage(types); break;
            case 2: REJETE(types); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

/* ------------------------------------------------------------------ */
/*  Menu des statistiques                                              */
/* ------------------------------------------------------------------ */
void menuStatistiques(listetypes types)
{
    int choix;
    FILE *f;

    do
    {
        printf("\n=== STATISTIQUES DE RECYCLAGE ===\n");
        printf("1. Pourcentage de dechets recycles\n");
        printf("2. Pourcentage de dechets rejetes\n");
        printf("3. Pourcentage de dechets tries\n");
        printf("4. Dangerosite des dechets\n");
        printf("5. Pourcentage par matiere\n");
        printf("6. Rapport complet (ecrit dans stat.txt)\n");
        printf("0. Retour\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1: pourcentage_recycle(NULL); break;
            case 2: pourcentage_rejete(NULL); break;
            case 3: pourcentage_trie(NULL); break;
            case 4: pourcentage_dangerosite(NULL, types); break;
            case 5: pourcentage_matiere(NULL); break;
            case 6:
                f = fopen("stat.txt", "w");
                if (f == NULL)
                {
                    printf("Impossible d'ecrire stat.txt.\n");
                    break;
                }
                pourcentage_recycle(f);
                pourcentage_rejete(f);
                pourcentage_trie(f);
                pourcentage_dangerosite(f, types);
                pourcentage_matiere(f);
                fclose(f);
                printf("Rapport ecrit dans stat.txt.\n");
                break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

/* ------------------------------------------------------------------ */
/*  Programme principal                                                */
/* ------------------------------------------------------------------ */
int main()
{
    listetypes types;
    Apport *apports;
    int choix;
    char fichierTypes[30] = "types.txt";
    char fichierApports[30] = "apports.txt";

    /* Initialisation */
    file_vide();
    creer_Arbre_Decision();
    types = chargerTypes(fichierTypes);
    apports = chargerApports(fichierApports);

    do
    {
        printf("\n========== CENTRE DE RECYCLAGE INTELLIGENT ==========\n");
        printf("1. Gestion des types de dechets\n");
        printf("2. Gestion des apports\n");
        printf("3. Tri des apports\n");
        printf("4. File des lots en attente de traitement\n");
        printf("5. Expedition des matieres (camion)\n");
        printf("6. Orientation des dechets (arbre de decision)\n");
        printf("7. Tracabilite\n");
        printf("8. Statistiques\n");
        printf("0. Quitter (sauvegarde automatique)\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1: menuGestionTypes(&types, fichierTypes); break;
            case 2: menuGestionApports(types, &apports, fichierApports); break;
            case 3: Menu_du_tri(apports, types); break;
            case 4: Menu_file_lots(); break;
            case 5: menuExpedition(types); break;
            case 6: menuOrientation(); break;
            case 7: menuTracabilite(types); break;
            case 8: menuStatistiques(types); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);

    /* Sauvegardes */
    sauvegarderTypes(types, fichierTypes);
    sauvegarderApports(apports, fichierApports);
    sauvegarder_historique_tri("historique_tri.txt");

    /* Liberation de toute la memoire */
    libererArbreDecision();
    liberer_colis();
    liberer_historique_expedition();
    liberer_toutes_les_files();
    liberer_liste_tri();
    libererListeApports(apports);
    libererListeTypes(types);

    printf("Au revoir.\n");
    return 0;
}