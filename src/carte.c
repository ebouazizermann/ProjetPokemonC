#include "carte.h"
#include "evenement.h"
#include <stdio.h>
#include <string.h>


Carte carte_creer(const char* nom, int lignes, int colonnes) {
    Carte c;
    int i;
    int j;

    if (lignes < 5) lignes = 5;
    if (lignes > CARTE_MAX_LIGNES) lignes = CARTE_MAX_LIGNES;
    if (colonnes < 5) colonnes = 5;
    if (colonnes > CARTE_MAX_COLONNES) colonnes = CARTE_MAX_COLONNES;

    strncpy(c.nom, nom, 31);
    c.nom[31] = '\0';
    c.lignes = lignes;
    c.colonnes = colonnes;
    c.depart_x = 1;
    c.depart_y = 1;

    for (i = 0; i < c.lignes; i++) {
        for (j = 0; j < c.colonnes; j++) {
            if (i == 0 || i == c.lignes - 1 || j == 0 || j == c.colonnes - 1) {
                c.grille[i][j] = CASE_MUR;
            } else {
                c.grille[i][j] = CASE_SOL;
            }
        }
    }

    c.grille[c.depart_y][c.depart_x] = CASE_DEPART;
    return c;
}

void carte_afficher(const Carte* c) {
    int i;
    int j;

    if (c == NULL) return;

    printf("\n=== Carte : %s (%dx%d) ===\n   ", c->nom, c->colonnes, c->lignes);
    for (j = 0; j < c->colonnes; j++) {
        printf("%d", j % 10);
    }
    printf("\n");

    for (i = 0; i < c->lignes; i++) {
        printf("%2d ", i);
        for (j = 0; j < c->colonnes; j++) {
            printf("%c", c->grille[i][j]);
        }
        printf("\n");
    }
    printf("Legende : [%c] Sol  [%c] Mur  [%c] Herbes  [%c] Soin  [%c] Depart [%c] PC [%c] Barriere [%c] Foret\n",
           CASE_SOL, CASE_MUR, CASE_HERBE, CASE_SOIN, CASE_DEPART, CASE_PC, CASE_BARRIERE, CASE_FORET);
}

int carte_placer_element(Carte* c, int x, int y, char element) {
    if (c == NULL) return 0;
    if (x < 0 || x >= c->colonnes || y < 0 || y >= c->lignes) {
        return 0;
    }
    if (element != CASE_SOL && element != CASE_MUR && element != CASE_HERBE &&
        element != CASE_SOIN && element != CASE_DEPART) {
        return 0;
    }

    if (element == CASE_DEPART) {
        c->grille[c->depart_y][c->depart_x] = CASE_SOL;
        c->depart_x = x;
        c->depart_y = y;
    }

    c->grille[y][x] = element;
    return 1;
}

void carte_remplir_zone(Carte* c, int x1, int y1, int x2, int y2, char element) {
    int i;
    int j;
    int tmp;

    if (c == NULL) return;

    if (x1 > x2) {
        tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y1 > y2) {
        tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    for (i = y1; i <= y2; i++) {
        for (j = x1; j <= x2; j++) {
            carte_placer_element(c, j, i, element);
        }
    }
}

int carte_sauvegarder(const Carte* c, const char* chemin_fichier) {
    FILE* f;
    int i;
    int j;

    if (c == NULL || chemin_fichier == NULL) return 0;

    f = fopen(chemin_fichier, "w");
    if (f == NULL) {
        return 0;
    }

    fprintf(f, "%s\n", c->nom);
    fprintf(f, "%d %d %d %d\n", c->lignes, c->colonnes, c->depart_x, c->depart_y);

    for (i = 0; i < c->lignes; i++) {
        for (j = 0; j < c->colonnes; j++) {
            fputc(c->grille[i][j], f);
        }
        fputc('\n', f);
    }

    fclose(f);
    return 1;
}

int carte_charger(Carte* c, const char* chemin_fichier) {
    FILE* f;
    int i;
    int j;
    int ch;

    if (c == NULL || chemin_fichier == NULL) return 0;

    f = fopen(chemin_fichier, "r");
    if (f == NULL) {
        return 0;
    }

    if (fscanf(f, "%31s", c->nom) != 1) {
        fclose(f);
        return 0;
    }
    if (fscanf(f, "%d %d %d %d", &c->lignes, &c->colonnes, &c->depart_x, &c->depart_y) != 4) {
        fclose(f);
        return 0;
    }

    while ((ch = fgetc(f)) != '\n' && ch != EOF) {}

    for (i = 0; i < c->lignes; i++) {
        for (j = 0; j < c->colonnes; j++) {
            ch = fgetc(f);
            if (ch == EOF || ch == '\n') {
                c->grille[i][j] = CASE_SOL;
            } else {
                c->grille[i][j] = (char)ch;
            }
        }
        while ((ch = fgetc(f)) != '\n' && ch != EOF) {}
    }

    fclose(f);
    return 1;
}

void carte_editeur_interactif(Carte* c) {
    int choix = 0;
    int x1, y1, x2, y2;
    char elem;
    char fichier[64];

    if (c == NULL) return;

    while (choix != 5) {
        carte_afficher(c);
        printf("\n--- EDITEUR DE TERRAIN ---\n");
        printf("1. Placer un element sur une case (x, y)\n");
        printf("2. Remplir une zone rectangulaire (x1, y1 -> x2, y2)\n");
        printf("3. Sauvegarder la carte dans un fichier\n");
        printf("4. Charger une carte depuis un fichier\n");
        printf("5. Quitter l'editeur\n");
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n') {}
            choix = 0;
            continue;
        }

        if (choix == 1) {
            printf("Coordonnees x (colonne) et y (ligne) : ");
            if (scanf("%d %d", &x1, &y1) != 2) {
                while (getchar() != '\n') {}
                continue;
            }
            printf("Element ('.' sol, '#' mur, 'H' herbe, 'S' soin, 'D' depart) : ");
            if (scanf(" %c", &elem) != 1) {
                while (getchar() != '\n') {}
                continue;
            }
            if (carte_placer_element(c, x1, y1, elem)) {
                printf("Element place !\n");
            } else {
                printf("Erreur : coordonnees ou element invalide.\n");
            }
        } else if (choix == 2) {
            printf("Coin haut-gauche (x1 y1) et bas-droite (x2 y2) : ");
            if (scanf("%d %d %d %d", &x1, &y1, &x2, &y2) != 4) {
                while (getchar() != '\n') {}
                continue;
            }
            printf("Element ('.' sol, '#' mur, 'H' herbe, 'S' soin) : ");
            if (scanf(" %c", &elem) != 1) {
                continue;
            }
            carte_remplir_zone(c, x1, y1, x2, y2, elem);
            printf("Zone remplie !\n");
        } else if (choix == 3) {
            printf("Nom du fichier de sauvegarde (ex: route1.map) : ");
            if (scanf("%63s", fichier) != 1) {
                continue;
            }
            if (carte_sauvegarder(c, fichier)) {
                printf("Carte sauvegardee dans %s !\n", fichier);
            } else {
                printf("Erreur lors de la sauvegarde.\n");
            }
        } else if (choix == 4) {
            printf("Nom du fichier a charger : ");
            if (scanf("%63s", fichier) != 1) {
                continue;
            }
            if (carte_charger(c, fichier)) {
                printf("Carte chargee depuis %s !\n", fichier);
            } else {
                printf("Impossible d'ouvrir %s.\n", fichier);
            }
        }
    }
}
