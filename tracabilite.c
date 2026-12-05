#include <stdio.h>
#include <string.h>
#include "tracabilite.h"
#include "types_dechets.h"
#include "file_lots.h"

#define FORMAT_JOURNAL "%d;%14[^;];%29[^;];%d;%f;%f;%f;%d;%d;%d;%14[^;];%10[^;];%10[^\n]\n"

void EnregistrerDechet(typedechet d, lot *l, const char *statut) {
    FILE *f;
    const char *evacuation;

    f = fopen("tracabilite.txt", "a");
    if (f == NULL) {
        printf("Impossible d'ouvrir ce fichier.\n");
        return;
    }
    /* une date vide casserait la relecture du journal : on ecrit "-" a la place */
    if (l->dateEvacuation[0] == '\0')
        evacuation = "-";
    else
        evacuation = l->dateEvacuation;
    fprintf(f, "%d;%s;%s;%d;%.2f;%.2f;%.2f;%d;%d;%d;%s;%s;%s\n", d.id, d.code, d.nom, d.danger, d.stockactuelkg, d.poidsmaxkg, d.prixvalorisationkg, d.actif, d.duree_procesus_recyclage_par_jours, l->idlot, statut, l->dateEntree, evacuation);
    fclose(f);
}

/* Lecture integrale et affichage du journal de tracabilite */
void affichage(Noeud_dechet *dec) {
    typedechet d;
    lot l;
    char statut[15];
    FILE *f;

    if (dec == NULL) {
        printf("Pas de dechets.\n");
        return;
    }
    f = fopen("tracabilite.txt", "r");
    if (f == NULL) {
        printf("Impossible d'ouvrir ce fichier.\n");
        return;
    }
    printf("\n=== JOURNAL DE TRACABILITE DES DECHETS ===\n");
    /* on lit TOUTES les lignes du fichier : fscanf renvoie 13 quand la ligne est complete */
    while (fscanf(f, FORMAT_JOURNAL, &d.id, d.code, d.nom, &d.danger, &d.stockactuelkg, &d.poidsmaxkg, &d.prixvalorisationkg, &d.actif, &d.duree_procesus_recyclage_par_jours, &l.idlot, statut, l.dateEntree, l.dateEvacuation) == 13) {
        printf("%-5d | %-10s | %-15s | %-3d | %-5d | %-12s | %-10s | %-10s\n", d.id, d.code, d.nom, d.danger, l.idlot, statut, l.dateEntree, l.dateEvacuation);
    }
    fclose(f);
}

/* Affiche les lignes dont le statut est REJETE et leur nombre */
void REJETE(Noeud_dechet *dec) {
    typedechet d;
    lot l;
    char statut[15];
    FILE *f;
    int n;

    if (dec == NULL) {
        printf("Pas de dechets.\n");
        return;
    }
    f = fopen("tracabilite.txt", "r");
    if (f == NULL) {
        printf("Impossible d'ouvrir ce fichier.\n");
        return;
    }
    n = 0;
    while (fscanf(f, FORMAT_JOURNAL, &d.id, d.code, d.nom, &d.danger, &d.stockactuelkg, &d.poidsmaxkg, &d.prixvalorisationkg, &d.actif, &d.duree_procesus_recyclage_par_jours, &l.idlot, statut, l.dateEntree, l.dateEvacuation) == 13) {
        if (strcmp(statut, "REJETE") == 0) {
            printf("%-5d | %-10s | %-15s | lot %-5d | %-10s\n", d.id, d.code, d.nom, l.idlot, l.dateEntree);
            n++;
        }
    }
    fclose(f);
    if (n == 0)
        printf("Aucun dechet rejete trouve.\n");
    else
        printf("Nombre total de dechets rejetes : %d\n", n);
}