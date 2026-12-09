#include "combat.h"
#include "pokemon.h"
#include "progression.h"
#include <stdio.h>
#include <stdlib.h>

static int trouver_premier_vivant(const Dresseur* d) {
    int i;
    for (i = 0; i < d->nb_pokemon; i++) {
        if (!pokemon_est_ko(&d->equipe[i])) {
            return i;
        }
    }
    return -1;
}

static int choisir_pokemon_equipe(const Dresseur* d, int index_actuel, int obligatoire) {
    int i;
    int choix;

    while (1) {
        printf("\n--- Votre Equipe ---\n");
        for (i = 0; i < d->nb_pokemon; i++) {
            printf("%d. %s (Niv.%d) - PV: %d/%d %s\n",
                   i + 1,
                   d->equipe[i].nom,
                   d->equipe[i].niveau,
                   d->equipe[i].pv_actuel,
                   d->equipe[i].pv_max,
                   pokemon_est_ko(&d->equipe[i]) ? "[KO]" : (i == index_actuel ? "[ACTIF]" : ""));
        }
        if (!obligatoire) {
            printf("0. Annuler\n");
        }
        printf("Choisissez un Pokemon : ");

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n') {}
            continue;
        }

        if (!obligatoire && choix == 0) {
            return -1;
        }

        if (choix >= 1 && choix <= d->nb_pokemon) {
            int idx = choix - 1;
            if (idx == index_actuel) {
                printf("Ce Pokemon est deja au combat !\n");
            } else if (pokemon_est_ko(&d->equipe[idx])) {
                printf("Ce Pokemon est KO et ne peut pas combattre !\n");
            } else {
                return idx;
            }
        } else {
            printf("Choix invalide.\n");
        }
    }
}

static void tour_sauvage(Pokemon* sauvage, Pokemon* cible) {
    int idx_cap;
    if (pokemon_est_ko(sauvage) || sauvage->nb_capacites <= 0) {
        return;
    }
    idx_cap = rand() % sauvage->nb_capacites;
    capacite_utiliser(&sauvage->capacites[idx_cap], sauvage, cible);
}

static int tenter_capture(Dresseur* d, const Pokemon* sauvage) {

    printf("Vous lancez une Pokeball sur %s...\n", sauvage->nom);
    if (((rand() % 100) + 1) <= (90 - ((sauvage->pv_actuel * 65) / sauvage->pv_max))) {
        if (d->nb_pokemon < EQUIPE_MAX) {
            printf("Felicitations ! %s a ete capture et rejoint votre equipe !\n", sauvage->nom);
            d->equipe[d->nb_pokemon] = *sauvage;
            pokemon_reinitialiser_crans(&d->equipe[d->nb_pokemon]);
            d->nb_pokemon++;
        } else {
            printf("Felicitations ! %s a ete capture ! Votre equipe est pleine, il est envoye dans le PC.\n", sauvage->nom);
            if (stockage_ajouter(&d->pc, *sauvage)) { 
                pokemon_reinitialiser_crans(&d->pc.pokemons[d->pc.nb - 1]); 
            }
        }
        return 1;
    }

    printf("Oh non ! %s s'est libere !\n", sauvage->nom);
    return 0;
}

void combat_lancer_sauvage(Dresseur* d, Pokemon sauvage) {
    int idx_actif;
    Pokemon* actif;
    int action;
    int i;

    if (d == NULL || d->nb_pokemon <= 0) {
        return;
    }

    idx_actif = trouver_premier_vivant(d);
    if (idx_actif == -1) {
        printf("\nTous vos Pokemon sont KO ! Allez sur une case [S] pour vous soigner.\n");
        return;
    }

    actif = &d->equipe[idx_actif];
    pokemon_reinitialiser_crans(actif);
    pokemon_reinitialiser_crans(&sauvage);

    printf("\n========================================\n");
    printf("Un %s sauvage (Niv.%d) apparait !\n", sauvage.nom, sauvage.niveau);
    printf("Go ! %s !\n", actif->nom);

    while (!pokemon_est_ko(&sauvage)) {
        printf("\n----------------------------------------\n");
        printf("%s (Niv.%d) : %d/%d PV  VS  %s (Niv.%d) : %d/%d PV\n",
               actif->nom, actif->niveau, actif->pv_actuel, actif->pv_max,
               sauvage.nom, sauvage.niveau, sauvage.pv_actuel, sauvage.pv_max);
        printf("1. Attaquer\n");
        printf("2. Changer de Pokemon\n");
        printf("3. Lancer une Pokeball\n");
        printf("4. Fuir\n");
        printf("Votre action : ");

        if (scanf("%d", &action) != 1) {
            while (getchar() != '\n') {}
            continue;
        }

        if (action == 1) {
            int choix_cap;
            printf("\nCapacites de %s :\n", actif->nom);
            for (i = 0; i < actif->nb_capacites; i++) {
                printf("%d. %s (PP: %d/%d)\n", i + 1, actif->capacites[i].nom,
                       actif->capacites[i].pp_actuel, actif->capacites[i].pp_max);
            }
            printf("0. Retour\nChoix : ");

            if (scanf("%d", &choix_cap) != 1) {
                while (getchar() != '\n') {}
                continue;
            }
            if (choix_cap == 0) continue;
            if (choix_cap < 1 || choix_cap > actif->nb_capacites) {
                printf("Capacite invalide.\n");
                continue;
            }

            if (actif->vitesse > sauvage.vitesse ||
               (actif->vitesse == sauvage.vitesse && (rand() % 2 == 0))) {
                capacite_utiliser(&actif->capacites[choix_cap - 1], actif, &sauvage);
                if (!pokemon_est_ko(&sauvage)) {
                    tour_sauvage(&sauvage, actif);
                }
            } else {
                tour_sauvage(&sauvage, actif);
                if (!pokemon_est_ko(actif)) {
                    capacite_utiliser(&actif->capacites[choix_cap - 1], actif, &sauvage);
                }
            }

        } else if (action == 2) {
            int nouveau = choisir_pokemon_equipe(d, idx_actif, 0);
            if (nouveau != -1) {
                pokemon_reinitialiser_crans(actif);
                idx_actif = nouveau;
                actif = &d->equipe[idx_actif];
                pokemon_reinitialiser_crans(actif);
                printf("Vous envoyez %s au combat !\n", actif->nom);
                tour_sauvage(&sauvage, actif);
            }

        } else if (action == 3) {
            if (tenter_capture(d, &sauvage)) {
                pokemon_reinitialiser_crans(actif);
                return;
            }
            tour_sauvage(&sauvage, actif);

        } else if (action == 4) {
            printf("Vous prenez la fuite !\n");
            pokemon_reinitialiser_crans(actif);
            return;

        } else {
            printf("Action invalide.\n");
            continue;
        }

        if (pokemon_est_ko(actif)) {
            printf("\n%s est KO !\n", actif->nom);
            pokemon_reinitialiser_crans(actif);

            if (trouver_premier_vivant(d) == -1) {
                printf("\nTous vos Pokemon sont hors combat... Vous avez perdu !\n");
                return;
            }

            idx_actif = choisir_pokemon_equipe(d, idx_actif, 1);
            actif = &d->equipe[idx_actif];
            pokemon_reinitialiser_crans(actif);
            printf("Vous envoyez %s !\n", actif->nom);
        }
    }

    printf("\nVictoire ! %s sauvage est KO !\n", sauvage.nom);
    pokemon_reinitialiser_crans(actif);
    
    progression_gagner_xp(actif, progression_xp_gagnee(&sauvage), courbe_moyenne);
}
