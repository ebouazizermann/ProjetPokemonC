#include "interface.h"
#include "capacite.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void interface_afficher_titre(void) {
    printf("\n========================================\n");
    printf("          MAMAN JE VEUX LE POKEMON !          \n");
    printf("========================================\n");
}

void interface_afficher_pokemon(const Pokemon* p) {
    int i;
    if (p == NULL) return;

    printf("\n--- %s [%s] (Niv. %d) ---\n", p->nom, type_vers_chaine(p->type), p->niveau);
    printf("PV : %d/%d | ATQ : %d | DEF : %d | ATQ.SPE : %d | DEF.SPE : %d | VIT : %d\n",
           p->pv_actuel, p->pv_max, p->attaque, p->defense,
           p->attaque_speciale, p->defense_speciale, p->vitesse);
    printf("Capacites (%d/4) :\n", p->nb_capacites);
    for (i = 0; i < p->nb_capacites; i++) {
        capacite_afficher(&p->capacites[i]);
    }
}

void interface_soigner_equipe(Dresseur* d) {
    int i;
    int j;
    if (d == NULL) return;

    for (i = 0; i < d->nb_pokemon; i++) {
        d->equipe[i].pv_actuel = d->equipe[i].pv_max;
        for (j = 0; j < d->equipe[i].nb_capacites; j++) {
            capacite_restaurer_pp(&d->equipe[i].capacites[j]);
        }
    }
    printf("\n[Centre de Soin] Toute votre equipe a recupere ses PV et ses PP !\n");
}

void interface_afficher_carte_jeu(const Carte* c, const Dresseur* d) {
    int i;
    int j;
    if (c == NULL || d == NULL) return;

    printf("\n=== %s | Dresseur : %s (%d, %d) ===\n", c->nom, d->nom, d->pos_x, d->pos_y);
    for (i = 0; i < c->lignes; i++) {
        for (j = 0; j < c->colonnes; j++) {
            if (i == d->pos_y && j == d->pos_x) {
                printf("@");
            } else {
                printf("%c", c->grille[i][j]);
            }
        }
        printf("\n");
    }
    printf("Legende : [@] Vous  [.] Sol  [#] Mur  [H] Herbes  [S] Soin\n");
}

static Pokemon creer_pokemon_sauvage(void) {
    int choix = rand() % 3;
    Pokemon sauvage;
    Capacite charge = capacite_creer("Charge", "Une attaque physique basique.",
                                     TYPE_NORMAL, PHYSIQUE, EFFET_AUCUN, 35, 95, 35);

    if (choix == 0) {
        sauvage = pokemon_creer("Rattata", TYPE_NORMAL, 35, 12, 8, 9, 9, 15);
    } else if (choix == 1) {
        sauvage = pokemon_creer("Roucool", TYPE_NORMAL, 38, 11, 10, 10, 10, 14);
    } else {
        sauvage = pokemon_creer("Ptitard", TYPE_EAU, 40, 11, 12, 10, 10, 16);
    }

    pokemon_apprendre_capacite(&sauvage, charge);
    return sauvage;
}

void interface_combat_sauvage(Dresseur* d) {
    Pokemon sauvage;
    Pokemon* actif;
    int choix;
    int i;

    if (d == NULL || d->nb_pokemon == 0) return;

    actif = &d->equipe[0];
    if (pokemon_est_ko(actif)) {
        printf("\nVotre Pokemon est KO ! Allez sur une case [S] pour le soigner.\n");
        return;
    }

    sauvage = creer_pokemon_sauvage();
    printf("\n!!! Un %s sauvage apparait !!!\n", sauvage.nom);

    while (!pokemon_est_ko(actif) && !pokemon_est_ko(&sauvage)) {
        printf("\n----------------------------------------\n");
        printf("%s : %d/%d PV  VS  %s : %d/%d PV\n",
               actif->nom, actif->pv_actuel, actif->pv_max,
               sauvage.nom, sauvage.pv_actuel, sauvage.pv_max);
        printf("Choisissez une action :\n");
        for (i = 0; i < actif->nb_capacites; i++) {
            printf("%d. %s (PP: %d/%d)\n", i + 1, actif->capacites[i].nom,
                   actif->capacites[i].pp_actuel, actif->capacites[i].pp_max);
        }
        printf("0. Fuir le combat\n");
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n') {}
            continue;
        }

        if (choix == 0) {
            printf("Vous prenez la fuite !\n");
            return;
        }

        if (choix >= 1 && choix <= actif->nb_capacites) {
            capacite_utiliser(&actif->capacites[choix - 1], actif, &sauvage);
            if (!pokemon_est_ko(&sauvage)) {
                capacite_utiliser(&sauvage.capacites[0], &sauvage, actif);
            }
        } else {
            printf("Choix invalide.\n");
        }
    }

    if (pokemon_est_ko(&sauvage)) {
        printf("\nVictoire ! %s sauvage est KO !\n", sauvage.nom);
    } else {
        printf("\nDefaite... %s est KO !\n", actif->nom);
    }
}

void interface_boucle_jeu(Dresseur* d, Carte* c) {
    char commande = '\0';
    int nx;
    int ny;
    char case_actuelle;

    if (d == NULL || c == NULL) return;

    d->pos_x = c->depart_x;
    d->pos_y = c->depart_y;

    while (commande != 'p' && commande != 'P') {
        interface_afficher_carte_jeu(c, d);
        printf("Deplacement : [z] Haut | [s] Bas | [q] Gauche | [d] Droite\n");
        printf("Actions     : [e] Equipe | [p] Quitter la partie\n");
        printf("Commande : ");
        scanf(" %c", &commande);

        nx = d->pos_x;
        ny = d->pos_y;

        if (commande == 'z' || commande == 'Z') ny--;
        else if (commande == 's' || commande == 'S') ny++;
        else if (commande == 'q' || commande == 'Q') nx--;
        else if (commande == 'd' || commande == 'D') nx++;
        else if (commande == 'e' || commande == 'E') {
            interface_afficher_pokemon(&d->equipe[0]);
            continue;
        } else if (commande == 'p' || commande == 'P') {
            break;
        } else {
            printf("Touche non reconnue.\n");
            continue;
        }

        if (nx < 0 || nx >= c->colonnes || ny < 0 || ny >= c->lignes ||
            c->grille[ny][nx] == CASE_MUR) {
            printf("Passage bloque par un obstacle !\n");
            continue;
        }

        d->pos_x = nx;
        d->pos_y = ny;
        case_actuelle = c->grille[ny][nx];

        if (case_actuelle == CASE_SOIN) {
            interface_soigner_equipe(d);
        } else if (case_actuelle == CASE_HERBE) {
            if ((rand() % 100) < 30) {
                interface_combat_sauvage(d);
            }
        }
    }
}

static Dresseur creer_dresseur_depart(void) {
    Dresseur d;
    int choix = 0;
    Pokemon starter;
    Capacite charge = capacite_creer("Charge", "Charge l'ennemi de tout son poids.",
                                     TYPE_NORMAL, PHYSIQUE, EFFET_AUCUN, 40, 100, 35);

    printf("Entrez votre nom de dresseur : ");
    scanf("%31s", d.nom);
    d.nb_pokemon = 1;
    d.pos_x = 1;
    d.pos_y = 1;

    while (choix < 1 || choix > 3) {
        printf("\nChoisissez votre Pokemon de depart :\n");
        printf("1. Salameche (Feu)\n");
        printf("2. Carapuce (Eau)\n");
        printf("3. Bulbizarre (Plante)\n");
        printf("Votre choix : ");
        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n') {}
            choix = 0;
        }
    }

    if (choix == 1) {
        starter = pokemon_creer("Salameche", TYPE_FEU, 50, 15, 18, 10, 12, 16);
        pokemon_apprendre_capacite(&starter, charge);
        pokemon_apprendre_capacite(&starter, capacite_creer("Flammeche", "Petite flamme.", TYPE_FEU, SPECIALE, EFFET_AUCUN, 40, 100, 25));
    } else if (choix == 2) {
        starter = pokemon_creer("Carapuce", TYPE_EAU, 52, 12, 14, 15, 15, 12);
        pokemon_apprendre_capacite(&starter, charge);
        pokemon_apprendre_capacite(&starter, capacite_creer("Pistolet a O", "Jet d'eau rapide.", TYPE_EAU, SPECIALE, EFFET_AUCUN, 40, 100, 25));
    } else {
        starter = pokemon_creer("Bulbizarre", TYPE_PLANTE, 55, 12, 15, 14, 14, 11);
        pokemon_apprendre_capacite(&starter, charge);
        pokemon_apprendre_capacite(&starter, capacite_creer("Fouet Lianes", "Frappe avec des lianes.", TYPE_PLANTE, PHYSIQUE, EFFET_AUCUN, 45, 100, 25));
    }

    d.equipe[0] = starter;
    return d;
}

void interface_menu_principal(void) {
    int choix = 0;
    Carte carte_jeu;
    Dresseur joueur;

    carte_jeu = carte_creer("Route_01", 12, 24);
    carte_remplir_zone(&carte_jeu, 3, 2, 8, 5, CASE_HERBE);
    carte_placer_element(&carte_jeu, 18, 3, CASE_SOIN);

    while (choix != 3) {
        interface_afficher_titre();
        printf("1. Nouvelle partie\n");
        printf("2. Editeur de terrain\n");
        printf("3. Quitter\n");
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n') {}
            choix = 0;
            continue;
        }

        if (choix == 1) {
            joueur = creer_dresseur_depart();
            interface_boucle_jeu(&joueur, &carte_jeu);
        } else if (choix == 2) {
            carte_editeur_interactif(&carte_jeu);
        } else if (choix == 3) {
            printf("A bientot !\n");
        } else {
            printf("Option invalide.\n");
        }
    }
}