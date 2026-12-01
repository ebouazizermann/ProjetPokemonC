#ifndef DEF_HEADER_CAPACITE
#define DEF_HEADER_CAPACITE

typedef struct Pokemon Pokemon;

typedef enum {
    PHYSIQUE,
    SPECIALE,
    STATUT
}CategorieCapacite;

typedef struct {
    char nom[32];
    char description[200];
    CategorieCapacite categorie;
    int puissance;
    int precision;
    int pp_max;
    int pp_actuel;
}Capacite;

Capacite capacite_creer(const char* nom,const char* description, CategorieCapacite categorie, int puissance, int precision, int pp_max);
void capacite_utiliser(Capacite* c, Pokemon* lanceur, Pokemon* cible);

#endif