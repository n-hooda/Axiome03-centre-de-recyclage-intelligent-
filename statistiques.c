#include <stdio.h>
#include <string.h>
#include "tri.h"
#include "statistiques.h"
#include "types_dechets.h"
#include "file_lots.h"

/* Le parametre f est le fichier deja ouvert par l'appelant : on n'ouvre rien ici */

float pourcentage_recycle(FILE* f){
    float totalentre;
    float p;

    totalentre = totalentree();
    if (totalentre <= 0)
        p = 0;
    else
        p = (total_quantite_traitee() / totalentre) * 100;
    printf("Pourcentage de dechets recycles : %.2f %%\n", p);
    if (f != NULL)
        fprintf(f, "Pourcentage de dechets recycles : %.2f %%\n", p);
    return p;
}

float pourcentage_rejete(FILE* f){
    float totalentre;
    float p;

    totalentre = totalentree();
    if (totalentre <= 0)
        p = 0;
    else
        p = (totalRejete() / totalentre) * 100;
    printf("Pourcentage de dechets rejetes : %.2f %%\n", p);
    if (f != NULL)
        fprintf(f, "Pourcentage de dechets rejetes : %.2f %%\n", p);
    return p;
}

float pourcentage_trie(FILE* f){
    float totalentre;
    float p;

    totalentre = totalentree();
    if (totalentre <= 0)
        p = 0;
    else
        p = (totalTrie() / totalentre) * 100;
    printf("Pourcentage de dechets tries : %.2f %%\n", p);
    if (f != NULL)
        fprintf(f, "Pourcentage de dechets tries : %.2f %%\n", p);
    return p;
}

void pourcentage_matiere(FILE* f){
    char max[30], min[30];
    float pmax, pmin, total;
    matiere T[5];
    int i;
    int id;

    strcpy(T[0].nom, "Plastique");
    strcpy(T[1].nom, "Papier");
    strcpy(T[2].nom, "Metaux");
    strcpy(T[3].nom, "Biodechets");
    strcpy(T[4].nom, "Verre");
    total = totalentree();
    for (i = 0; i < 5; i++) {
        printf("donner l'identifiant de %s : ", T[i].nom);
        scanf("%d", &id);
        if (total > 0)
            T[i].pourcentage = (totalentreeParType(id) / total) * 100;
        else
            T[i].pourcentage = 0;
    }
    pmax = T[0].pourcentage;
    pmin = T[0].pourcentage;
    strcpy(max, T[0].nom);
    strcpy(min, T[0].nom);
    for (i = 0; i < 5; i++) {
        printf("Pourcentage de %s : %.2f %%\n", T[i].nom, T[i].pourcentage);
        if (f != NULL)
            fprintf(f, "Pourcentage de %s : %.2f %%\n", T[i].nom, T[i].pourcentage);
        if (T[i].pourcentage > pmax) {
            pmax = T[i].pourcentage;
            strcpy(max, T[i].nom);
        }
        if (T[i].pourcentage < pmin) {
            pmin = T[i].pourcentage;
            strcpy(min, T[i].nom);
        }
    }
    printf("La matiere la plus presente : %s (%.2f %%)\n", max, pmax);
    printf("La matiere la moins presente : %s (%.2f %%)\n", min, pmin);
    if (f != NULL) {
        fprintf(f, "La matiere la plus presente : %s (%.2f %%)\n", max, pmax);
        fprintf(f, "La matiere la moins presente : %s (%.2f %%)\n", min, pmin);
    }
}

void pourcentage_dangerosite(FILE* f, listetypes L){
    float dangereux, normal, total;
    float pd, pn;

    dangereux = total_entreParpriorite(2, L);
    normal = total_entreParpriorite(1, L);
    total = dangereux + normal;
    if (total <= 0) {
        pd = 0;
        pn = 0;
    } else {
        pd = (dangereux / total) * 100;
        pn = (normal / total) * 100;
    }
    printf("Pourcentage de dechets dangereux : %.2f %%\n", pd);
    printf("Pourcentage de dechets a priorite normale : %.2f %%\n", pn);
    if (f != NULL) {
        fprintf(f, "Pourcentage de dechets dangereux : %.2f %%\n", pd);
        fprintf(f, "Pourcentage de dechets a priorite normale : %.2f %%\n", pn);
    }
}