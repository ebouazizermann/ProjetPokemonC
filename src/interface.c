#include "interface.h"
#include "capacite.h"
#include "combat.h"
#include "evenement.h"
#include "carte.h"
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
    printf("Legende : [%c] Sol  [%c] Mur  [%c] Herbes  [%c] Soin  [%c] Depart [%c] PC [%c] Barriere [%c] Foret\n",
           CASE_SOL, CASE_MUR, CASE_HERBE, CASE_SOIN, CASE_DEPART, CASE_PC, CASE_BARRIERE, CASE_FORET);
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

    if (d == NULL || d->nb_pokemon == 0) return;

    actif = &d->equipe[0];
    if (pokemon_est_ko(actif)) {
        printf("\nVotre Pokemon est KO ! Allez sur une case [S] pour le soigner.\n");
        return;
    }

    sauvage = creer_pokemon_sauvage();
    printf("\n!!! Un %s sauvage apparait !!!\n", sauvage.nom);
    combat_lancer_sauvage(d, sauvage);

}

void interface_boucle_jeu(Dresseur* d, Carte* c) {
    char commande = '\0';
    int nx;
    int ny;

    if (d == NULL || c == NULL) return;

    d->pos_x = c->depart_x;
    d->pos_y = c->depart_y;

    while (commande != 'p' && commande != 'P') {
        interface_afficher_carte_jeu(c, d);
        printf("Deplacement : [z] Haut | [s] Bas | [q] Gauche | [d] Droite\n");
        printf("Actions     : [e] Equipe | [c] PC | [p] Quitter la partie\n");
        printf("Commande : ");
        if (scanf(" %c", &commande) != 1) {
            break;
        }

        nx = d->pos_x;
        ny = d->pos_y;

        if (commande == 'z' || commande == 'Z') ny--;
        else if (commande == 's' || commande == 'S') ny++;
        else if (commande == 'q' || commande == 'Q') nx--;
        else if (commande == 'd' || commande == 'D') nx++;
        else if (commande == 'c' || commande == 'C') {
            stockage_menu(d->equipe, &d->nb_pokemon, &d->pc);
            continue;
        } else if (commande == 'e' || commande == 'E') {
            interface_afficher_pokemon(&d->equipe[0]);
            continue;
        } else if (commande == 'p' || commande == 'P') {
            break;
        } else {
            printf("Touche non reconnue.\n");
            continue;
        }

        if (nx < 0 || nx >= c->colonnes || ny < 0 || ny >= c->lignes) {
            printf("Passage bloque par un obstacle !\n");
            continue;
        }

        if (!evenement_peut_entrer(d, c->grille[ny][nx])) {
            continue;
        }

        d->pos_x = nx;
        d->pos_y = ny;
        evenement_declencher(d, c->grille[ny][nx]);
    }
}

static Dresseur creer_dresseur_depart(void) {
    Dresseur d;
    int choix = 0;
    Pokemon starter;
    Capacite charge = capacite_creer("Charge", "Charge l'ennemi de tout son poids.",
                                     TYPE_NORMAL, PHYSIQUE, EFFET_AUCUN, 40, 100, 35);

    printf("Entrez votre nom de dresseur : ");
    if (scanf("%31s", d.nom) != 1) {
        strcpy(d.nom, "Sacha");
    }
    d.nb_pokemon = 1;
    stockage_init(&d.pc);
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
    evenement_preparer_carte(&carte_jeu);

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
            stockage_liberer(&joueur.pc);
        } else if (choix == 2) {
            carte_editeur_interactif(&carte_jeu);
        } else if (choix == 3) {
            printf("A bientot !\n");
        } else {
            printf("Option invalide.\n");
        }
    }
}
