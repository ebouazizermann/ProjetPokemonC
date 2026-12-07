#include "progression.h"
#include <stdio.h>
#include <string.h>

int courbe_rapide(int niveau) {
    return (4 * niveau * niveau * niveau) / 5;
}

int courbe_moyenne(int niveau) {
    return niveau * niveau * niveau;
}

int progression_xp_gagnee(const Pokemon* vaincu) {
    return (50 * vaincu->niveau) / 7 + 5;
}

void apprendre_nouvelle_capacite(Pokemon* p) {
    if (strcmp(p->nom, "Salameche") == 0 && p->niveau == 3) {
        pokemon_apprendre_capacite(p, capacite_creer("Griffe", "Lacere l'ennemi avec ses griffes.",
                                                     TYPE_NORMAL, PHYSIQUE, EFFET_AUCUN, 40, 100, 35));
        printf("%s apprend Griffe !\n", p->nom);
    }
    if (strcmp(p->nom, "Carapuce") == 0 && p->niveau == 3) {
        pokemon_apprendre_capacite(p, capacite_creer("Ecume", "Projette des bulles sur l'ennemi.",
                                                     TYPE_EAU, SPECIALE, EFFET_AUCUN, 40, 100, 30));
        printf("%s apprend Ecume !\n", p->nom);
    }
    if (strcmp(p->nom, "Bulbizarre") == 0 && p->niveau == 3) {
        pokemon_apprendre_capacite(p, capacite_creer("Tranch'Herbe", "Lance des feuilles coupantes.",
                                                     TYPE_PLANTE, PHYSIQUE, EFFET_AUCUN, 55, 95, 25));
        printf("%s apprend Tranch'Herbe !\n", p->nom);
    }
}

void monter_niveau(Pokemon* p) {
    p->niveau++;
    p->pv_max += 3;
    p->pv_actuel += 3;
    p->attaque += 2;
    p->defense += 2;
    p->attaque_speciale += 2;
    p->defense_speciale += 2;
    p->vitesse += 1;

    printf("%s monte au niveau %d !\n", p->nom, p->niveau);
    apprendre_nouvelle_capacite(p);
}

void progression_gagner_xp(Pokemon* p, int xp, CourbeXP courbe) {
    p->xp += xp;
    printf("%s gagne %d points d'experience.\n", p->nom, xp);

    while (p->niveau < NIVEAU_MAX && p->xp >= courbe(p->niveau + 1)) {
        monter_niveau(p);
    }
}
