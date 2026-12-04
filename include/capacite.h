#ifndef DEF_HEADER_CAPACITE
#define DEF_HEADER_CAPACITE

typedef struct Pokemon Pokemon;

typedef enum {
    TYPE_NORMAL,
    TYPE_FEU,
    TYPE_EAU,
    TYPE_PLANTE,
    TYPE_ELECTRIK
} TypeElement;

typedef enum {
    PHYSIQUE,
    SPECIALE,
    STATUT
} CategorieCapacite;

typedef enum {
    EFFET_AUCUN,
    EFFET_SOIN,
    EFFET_BOOST_ATTAQUE,
    EFFET_BAISSE_DEFENSE,
    EFFET_BAISSE_PRECISION
} EffetStatut;

typedef struct {
    char nom[32];
    char description[200];
    TypeElement type;
    CategorieCapacite categorie;
    EffetStatut effet;
    int puissance;
    int precision;
    int pp_max;
    int pp_actuel;
} Capacite;

Capacite capacite_creer(const char* nom, const char* description, TypeElement type,
                        CategorieCapacite categorie, EffetStatut effet,
                        int puissance, int precision, int pp_max);

double capacite_calculer_efficacite(TypeElement type_attaque, TypeElement type_defenseur);
void capacite_utiliser(Capacite* c, Pokemon* lanceur, Pokemon* cible);
void capacite_afficher(const Capacite* c);
void capacite_restaurer_pp(Capacite* c);
const char* type_vers_chaine(TypeElement type);

#endif