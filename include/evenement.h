#ifndef DEF_HEADER_EVENEMENT
#define DEF_HEADER_EVENEMENT

#include "interface.h"

#define CASE_BARRIERE 'B'
#define CASE_FORET 'F'
#define CASE_PC 'P'

#define NIVEAU_BARRIERE 3

int evenement_meilleur_niveau(const Dresseur* d);

int evenement_peut_entrer(const Dresseur* d, char case_cible);

Pokemon creer_pokemon_foret(void);

void evenement_declencher(Dresseur* d, char case_actuelle);

void evenement_preparer_carte(Carte* c);

#endif
