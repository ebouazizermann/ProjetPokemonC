#include "evenement.h"
#include "combat.h"
#include <stdio.h>
#include <stdlib.h>

int evenement_meilleur_niveau(const Dresseur* d) {
    int i;
    int meilleur = 0;

    for (i = 0; i < d->nb_pokemon; i++) {
        if (d->equipe[i].niveau > meilleur) {
            meilleur = d->equipe[i].niveau;
        }
    }
    return meilleur;
}

int evenement_peut_entrer(const Dresseur* d, char case_cible) {
    if (case_cible == CASE_MUR) {
        printf("Passage bloque par un obstacle !\n");
        return 0;
    }

    if (case_cible == CASE_BARRIERE) {
        if (evenement_meilleur_niveau(d) < NIVEAU_BARRIERE) {
            printf("Un garde vous arrete : il faut un Pokemon de niveau %d pour entrer dans la foret !\n",
                   NIVEAU_BARRIERE);
            return 0;
        }
        printf("Le garde vous laisse passer. Bienvenue dans la foret !\n");
    }

    return 1;
}

Pokemon creer_pokemon_foret(void) {
    Pokemon sauvage;
    Capacite charge = capacite_creer("Charge", "Une attaque physique basique.",
                                     TYPE_NORMAL, PHYSIQUE, EFFET_AUCUN, 40, 100, 35);

    if (rand() % 2 == 0) {
        sauvage = pokemon_creer("Pikachu", TYPE_ELECTRIK, 50, 16, 18, 12, 14, 20);
        pokemon_apprendre_capacite(&sauvage, capacite_creer("Eclair", "Une petite decharge electrique.",
                                                            TYPE_ELECTRIK, SPECIALE, EFFET_AUCUN, 40, 100, 30));
    } else {
        sauvage = pokemon_creer("Mystherbe", TYPE_PLANTE, 55, 14, 17, 14, 15, 12);
        pokemon_apprendre_capacite(&sauvage, capacite_creer("Vole-Vie", "Draine l'energie de l'ennemi.",
                                                            TYPE_PLANTE, SPECIALE, EFFET_AUCUN, 35, 100, 25));
    }

    pokemon_apprendre_capacite(&sauvage, charge);
    sauvage.niveau = 4;
    return sauvage;
}

void evenement_declencher(Dresseur* d, char case_actuelle) {
    if (case_actuelle == CASE_SOIN) {
        interface_soigner_equipe(d);
    } else if (case_actuelle == CASE_HERBE) {
        if ((rand() % 100) < 30) {
            interface_combat_sauvage(d);
        }
    } else if (case_actuelle == CASE_FORET) {
        if ((rand() % 100) < 40) {
            printf("\n!!! Un Pokemon de la foret vous attaque !!!\n");
            combat_lancer_sauvage(d, creer_pokemon_foret());
        }
    } else if (case_actuelle == CASE_PC) {
        printf("\nVous allumez le PC.\n");
        stockage_menu(d->equipe, &d->nb_pokemon, &d->pc);
    }
}

void evenement_preparer_carte(Carte* c) {
    int y;

    for (y = 1; y < c->lignes - 1; y++) {
        c->grille[y][19] = CASE_MUR;
    }
    c->grille[6][19] = CASE_BARRIERE;

    for (y = 2; y < c->lignes - 2; y++) {
        c->grille[y][20] = CASE_FORET;
        c->grille[y][21] = CASE_FORET;
        c->grille[y][22] = CASE_FORET;
    }

    c->grille[9][10] = CASE_PC;
}
