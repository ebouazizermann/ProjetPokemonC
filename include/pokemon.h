#ifndef DEF_HEADER_POKEMON
#define DEF_HEADER_POKEMON

#include "capacite.h"

typedef struct Pokemon {
    char nom[32];
    TypeElement type;
    int pv_max;
    int pv_actuel;
    int attaque;
    int defense;
    int attaque_speciale;
    int defense_speciale;
    int vitesse;
    int precision;
    int esquive;
    int cran_attaque;
    int cran_defense;
    Capacite capacites[4];
    int nb_capacites;
    int niveau;
    int xp;
} Pokemon;

Pokemon pokemon_creer(const char* nom, TypeElement type, int pv_max, int attaque,
                      int attaque_speciale, int defense, int defense_speciale, int vitesse);
void pokemon_subir_degats(Pokemon* p, int degats);
int pokemon_est_ko(const Pokemon* p);
int pokemon_precision(int precision_lanceur, int esquive_cible);
int pokemon_apprendre_capacite(Pokemon* p, Capacite c);
int pokemon_stat_effective(int stat_base, int cran);
void pokemon_reinitialiser_crans(Pokemon* p);

#endif