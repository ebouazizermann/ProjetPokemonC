#include "pokemon.h"
#include <string.h>

Pokemon pokemon_creer(const char* nom, TypeElement type, int pv_max, int attaque,
                      int attaque_speciale, int defense, int defense_speciale, int vitesse) {
    Pokemon p;
    strncpy(p.nom, nom, 31);
    p.nom[31] = '\0';
    p.type = type;
    p.pv_max = pv_max;
    p.pv_actuel = pv_max;
    p.attaque = attaque;
    p.attaque_speciale = attaque_speciale;
    p.defense = defense;
    p.defense_speciale = defense_speciale;
    p.vitesse = vitesse;
    p.precision = 0;
    p.esquive = 0;
    p.cran_attaque = 0;
    p.cran_defense = 0;
    p.nb_capacites = 0;
    p.niveau = 1;
    p.xp = 0;
    return p;
}

void pokemon_subir_degats(Pokemon *p, int degats) {
    if (degats < 1) {
        degats = 1;
    }
    p->pv_actuel -= degats;
    if (p->pv_actuel < 0) {
        p->pv_actuel = 0;
    }
}

int pokemon_est_ko(const Pokemon *p) {
    return p->pv_actuel <= 0;
}

int pokemon_apprendre_capacite(Pokemon* p, Capacite c) {
    if (p == NULL || p->nb_capacites >= 4) {
        return 0;
    }
    p->capacites[p->nb_capacites] = c;
    p->nb_capacites++;
    return 1;
}

void pokemon_reinitialiser_crans(Pokemon* p) {
    p->cran_attaque = 0;
    p->cran_defense = 0;
    p->precision = 0;
}

int pokemon_stat_effective(int stat_base, int cran) {
    int resultat;

    if (cran < -6) cran = -6;
    if (cran > 6) cran = 6;
    
    if (cran < 0) {
        resultat = (stat_base * 2) / (2 - cran);
    } else {
        resultat = (stat_base * (2 + cran)) / 2;
    }

    if (resultat < 1) {
        resultat = 1;
    }
    return resultat;
}