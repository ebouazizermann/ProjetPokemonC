#ifndef DEF_HEADER_CARTE
#define DEF_HEADER_CARTE

#define CARTE_MAX_LIGNES 20
#define CARTE_MAX_COLONNES 40

#define CASE_SOL '.'
#define CASE_MUR '#'
#define CASE_HERBE 'H'
#define CASE_SOIN 'S'
#define CASE_DEPART 'D'

typedef struct {
    char nom[32];
    int lignes;
    int colonnes;
    int depart_x;
    int depart_y;
    char grille[CARTE_MAX_LIGNES][CARTE_MAX_COLONNES];
} Carte;

Carte carte_creer(const char* nom, int lignes, int colonnes);
void carte_afficher(const Carte* c);
int carte_placer_element(Carte* c, int x, int y, char element);
void carte_remplir_zone(Carte* c, int x1, int y1, int x2, int y2, char element);
int carte_sauvegarder(const Carte* c, const char* chemin_fichier);
int carte_charger(Carte* c, const char* chemin_fichier);
void carte_editeur_interactif(Carte* c);

#endif