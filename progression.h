#ifndef DEF_HEADER_PROGRESSION
#define DEF_HEADER_PROGRESSION

#include "pokemon.h"

#define NIVEAU_MAX 100

typedef int (*CourbeXP)(int niveau);

int courbe_rapide(int niveau);

int courbe_moyenne(int niveau);

int progression_xp_gagnee(const Pokemon* vaincu);

void apprendre_nouvelle_capacite(Pokemon* p);

void monter_niveau(Pokemon* p);

void progression_gagner_xp(Pokemon* p, int xp, CourbeXP courbe);

#endif
