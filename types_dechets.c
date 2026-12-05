#include "types_dechets.h"

/* Comparaison manuelle de deux chaines (retourne 1 si identiques, 0 sinon) */
int comparerChaines(char ch1[], char ch2[]) {
    int i = 0;
    while (ch1[i] != '\0' && ch2[i] != '\0') {
        if (ch1[i] != ch2[i]) {
            return 0;
        }
        i++;
    }
    if (ch1[i] == '\0' && ch2[i] == '\0') {
        return 1;
    }
    return 0;
}

/* Generer un nouvel identifiant automatiquement */
int genererNouvelId(listetypes L) {
    int maxId = 0;
    listetypes Q = L;
    while (Q != NULL) {
        if (Q->val.id > maxId) {
            maxId = Q->val.id;
        }
        Q = Q->suivant;
    }
    return maxId + 1;
}

/* Ajout en tete de liste (selon le modele du cours) */
listetypes ajout_tete_type(typedechet e, listetypes L) {
    listetypes p;
    p = (Noeud_dechet*)malloc(sizeof(Noeud_dechet));
    p->val = e;
    p->suivant = L;
    L = p;
    return L;
}

/* Recherche d'un type de dechet par son ID */
listetypes rechercherTypeParId(listetypes L, int id) {
    listetypes Q = L;
    while (Q != NULL) {
        if (Q->val.id == id) {
            return Q;
        }
        Q = Q->suivant;
    }
    return NULL;
}

/* Recherche d'un type de dechet par son Code */
listetypes rechercherTypeParCode(listetypes L, char code[]) {
    listetypes Q = L;
    while (Q != NULL) {
        if (comparerChaines(Q->val.code, code) == 1) {
            return Q;
        }
        Q = Q->suivant;
    }
    return NULL;
}

/* Ajouter un nouveau type de dechet */
listetypes ajouterTypeDechet(listetypes L) {
    typedechet nouveau;
    nouveau.id = genererNouvelId(L);

    printf("\n--- AJOUT D'UN TYPE DE DECHET ---\n");
    printf("Code unique (sans espaces, ex: PLAST) : ");
    scanf("%14s", nouveau.code);

    if (rechercherTypeParCode(L, nouveau.code) != NULL) {
        printf("Erreur : Ce code existe deja !\n");
        return L;
    }

    printf("Nom du dechet (sans espaces, ex: Plastique_PET) : ");
    scanf("%29s", nouveau.nom);

    do {
        printf("Niveau de danger (0: Non dangereux, 1: Dangereux) : ");
        scanf("%d", &nouveau.danger);
    } while ((nouveau.danger != 0) && (nouveau.danger != 1));

    do {
        printf("Capacite maximale de stockage (kg) : ");
        scanf("%f", &nouveau.poidsmaxkg);
    } while (nouveau.poidsmaxkg <= 0);

    do {
        printf("Prix de valorisation par kg (DT) : ");
        scanf("%f", &nouveau.prixvalorisationkg);
    } while (nouveau.prixvalorisationkg < 0);

    do {
        printf("Duree du processus de recyclage (jours) : ");
        scanf("%d", &nouveau.duree_procesus_recyclage_par_jours);
    } while (nouveau.duree_procesus_recyclage_par_jours < 0);

    nouveau.stockactuelkg = 0;
    nouveau.actif = 1;

    L = ajout_tete_type(nouveau, L);
    printf("Type ajoute avec succes (ID = %d).\n", nouveau.id);
    return L;
}

/* Afficher la liste des types de dechets */
void afficherTypesDechets(listetypes L, int uniquementAlertes) {
    listetypes Q = L;
    int compteur = 0;
    float taux;

    if (L == NULL) {
        printf("\nLa liste des types de dechets est vide.\n");
        return;
    }

    printf("\n--------------------------------------------------------------------------\n");
    printf("ID   | CODE       | NOM             |DANGER| STOCK(kg) | CAP.MAX  | PRIX\n");
    printf("--------------------------------------------------------------------------\n");

    while (Q != NULL) {
        if (Q->val.actif == 1) {
            taux = (Q->val.stockactuelkg / Q->val.poidsmaxkg) * 100;
            if ((uniquementAlertes == 0) || (taux >= 80)) {
                printf("%-4d | %-10s | %-15s | %-4d | %-9.2f | %-8.2f | %.2f\n",
                       Q->val.id, Q->val.code, Q->val.nom, Q->val.danger,
                       Q->val.stockactuelkg, Q->val.poidsmaxkg, Q->val.prixvalorisationkg);
                compteur++;
            }
        }
        Q = Q->suivant;
    }
    printf("--------------------------------------------------------------------------\n");

    if (compteur == 0) {
        printf("Aucun type de dechet a afficher.\n");
    }
}

/* Modifier un type de dechet existant */
void modifierTypeDechet(listetypes L) {
    int id;
    listetypes cible;

    printf("\nSaisir l'ID du type de dechet a modifier : ");
    scanf("%d", &id);

    cible = rechercherTypeParId(L, id);
    if ((cible == NULL) || (cible->val.actif == 0)) {
        printf("Type de dechet introuvable ou archive.\n");
        return;
    }

    printf("Modification de %s (%s)\n", cible->val.nom, cible->val.code);

    do {
        printf("Nouvelle poids maximal (kg) : ");
        scanf("%f", &cible->val.poidsmaxkg);
    } while (cible->val.poidsmaxkg <= 0);

    do {
        printf("Nouveau prix par kg (DT) : ");
        scanf("%f", &cible->val.prixvalorisationkg);
    } while (cible->val.prixvalorisationkg < 0);

    do {
        printf("Nouveau niveau de danger (0: Non dangereux, 1: Dangereux) : ");
        scanf("%d", &cible->val.danger);
    } while ((cible->val.danger != 0) && (cible->val.danger != 1));

    printf("Modification enregistree avec succes.\n");
}

/* Supprimer physiquement si stock == 0, sinon archiver */
listetypes supprimerOuArchiverType(listetypes L) {
    int id;
    listetypes courant = L;
    listetypes precedent = NULL;

    printf("\nSaisir l'ID du type de dechet a supprimer : ");
    scanf("%d", &id);

    while ((courant != NULL) && (courant->val.id != id)) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("ID introuvable.\n");
        return L;
    }

    if (courant->val.stockactuelkg > 0) {
        courant->val.actif = 0;
        printf("Stock non nul : le type a ete archive (desactive).\n");
    } else {
        if (precedent == NULL) {
            L = courant->suivant;
        } else {
            precedent->suivant = courant->suivant;
        }
        free(courant);
        printf("Type de dechet supprime definitivement.\n");
    }
    return L;
}

/* Sauvegarder la liste dans un fichier texte (selon le modele du cours) */
void sauvegarderTypes(listetypes L, char nomFichier[]) {
    FILE *f;
    listetypes Q = L;

    f = fopen(nomFichier, "w");
    if (f == NULL) {
        printf("Impossible d'ouvrir le fichier en mode ecriture.\n");
        return;
    }

    while (Q != NULL) {
        fprintf(f, "%d %s %s %d %f %f %f %d %d\n",
                Q->val.id, Q->val.code, Q->val.nom, Q->val.danger,
                Q->val.poidsmaxkg, Q->val.stockactuelkg,
                Q->val.prixvalorisationkg, Q->val.actif,
                Q->val.duree_procesus_recyclage_par_jours);
        Q = Q->suivant;
    }

    fclose(f);
}

/* Charger la liste depuis un fichier texte avec fscanf */
listetypes chargerTypes(char nomFichier[]) {
    FILE *f;
    listetypes L = NULL;
    typedechet temp;

    f = fopen(nomFichier, "r");
    if (f == NULL) {
        return NULL;
    }

    while (fscanf(f, "%d %14s %29s %d %f %f %f %d %d",
                  &temp.id, temp.code, temp.nom, &temp.danger,
                  &temp.poidsmaxkg, &temp.stockactuelkg,
                  &temp.prixvalorisationkg, &temp.actif,
                  &temp.duree_procesus_recyclage_par_jours) == 9) {
        L = ajout_tete_type(temp, L);
    }

    fclose(f);
    return L;
}

/* Liberer toute la memoire allouee pour la liste */
void libererListeTypes(listetypes L) {
    listetypes temp;
    while (L != NULL) {
        temp = L;
        L = L->suivant;
        free(temp);
    }
}

/* Menu de gestion du Module 1 */
void menuGestionTypes(listetypes *L, char nomFichier[]) {
    int choix;

    do {
        printf("\n=== MODULE 1 : GESTION DES TYPES DE DECHETS ===\n");
        printf("1. Ajouter un type de dechet\n");
        printf("2. Afficher tous les types actifs\n");
        printf("3. Afficher les alertes de capacite (>= 80%%)\n");
        printf("4. Modifier un type de dechet\n");
        printf("5. Supprimer / Archiver un type de dechet\n");
        printf("0. Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                *L = ajouterTypeDechet(*L);
                sauvegarderTypes(*L, nomFichier);
                break;
            case 2:
                afficherTypesDechets(*L, 0);
                break;
            case 3:
                afficherTypesDechets(*L, 1);
                break;
            case 4:
                modifierTypeDechet(*L);
                sauvegarderTypes(*L, nomFichier);
                break;
            case 5:
                *L = supprimerOuArchiverType(*L);
                sauvegarderTypes(*L, nomFichier);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}