#ifndef file_lots_h
#define file_lots_h
#define NB_PRIORITES 2

#define TRAITEMENT_VALIDE 1
#define TRAITEMENT_MEMOIRE_INSUFFISANTE -1
#define TRAITEMENT_FILE_VIDE 0

typedef struct lot
{
    int idlot;
    int idType;
    float quantiteKg;
    int niveauPriorite;
    char dateEntree[11];
    char dateEvacuation[11];
    struct lot *suivant;
} lot;
typedef struct file_lots
{
    lot *tete;
    lot *queue;
} file_lots;
typedef struct lot_traite
{
    int idlot;
    int idType;
    float quantiteKg;
    int niveauPriorite;
    struct lot_traite *suivant;
} lot_traite;

void file_vide();
int est_vide(int niveauPriorite);
int enfiler(int idtypes, float quantitekg, int niveaupriorite,const char *dateEntree, const char *dateEvacuation);
int defiler(int *idType, float *quantitekg);
lot *premier_lot(int niveaupriorite);

void afficher_file_en_attente_de_traitement();
int traiter_prochain_lot();
void afficher_lots_traites();

float quantite_en_attente_de_traitement();
float total_quantite_traitee();
float total_quantite_par_type(int idType);

void Menu_file_lots();

void liberer_file_lots();
void liberer_lots_traites();
void liberer_toutes_les_files();
int dernier_id_lot();   /* numero du dernier lot cree (0 si aucun) */
#endif