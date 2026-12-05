#ifndef TRACABILITE_H
#define TRACABILITE_H
#include <stdbool.h>
#include "types_dechets.h"
#include "file_lots.h"

void EnregistrerDechet(typedechet d, lot *l, const char *statut);
void affichage(Noeud_dechet *dec);
void REJETE(Noeud_dechet *dec);
bool Compatibilite(lot *l, typedechet dechet);
int DiffDuree(char dateEntree[11], char dateEvacuation[11]);

#endif