#ifndef decision_h
#define decision_h

typedef struct Noeud_decision Noeud_decision;
struct Noeud_decision
{
    char texte[100];
    int estfeuille;
    float quantitekg;
    struct Noeud_decision *left;
    struct Noeud_decision *right;
};

int orienter_Dechet(float quantiteKg);

void afficherBilanFilieres();
void afficherArbreDecision();

int hauteurArbreDecision();
int nombreFilieres();
float quantiteTotaleOrientee();

void creer_Arbre_Decision();

void menuOrientation();

void libererArbreDecision();

#endif