#include "stockage.h"
#include <stdio.h>
#include <stdlib.h>

void stockage_init(Stockage* s) {
    s->pokemons = NULL;
    s->nb = 0;
    s->capacite = 0;
}

int stockage_ajouter(Stockage* s, Pokemon p) {
    Pokemon* nouveau_tableau;
    int nouvelle_capacite;

    if (s->nb == s->capacite) {
        if (s->capacite == 0) {
            nouvelle_capacite = 4;
        } else {
            nouvelle_capacite = s->capacite * 2;
        }

        nouveau_tableau = realloc(s->pokemons, nouvelle_capacite * sizeof(Pokemon));
        if (nouveau_tableau == NULL) {
            printf("Erreur : plus de memoire pour le stockage.\n");
            return 0;
        }

        s->pokemons = nouveau_tableau;
        s->capacite = nouvelle_capacite;
    }

    s->pokemons[s->nb] = p;
    s->nb++;
    return 1;
}

int stockage_retirer(Stockage* s, int index, Pokemon* sortie) {
    int i;

    if (index < 0 || index >= s->nb) {
        return 0;
    }

    *sortie = s->pokemons[index];

    for (i = index; i < s->nb - 1; i++) {
        s->pokemons[i] = s->pokemons[i + 1];
    }
    s->nb--;
    return 1;
}

void stockage_afficher(const Stockage* s) {
    int i;

    printf("\n--- PC (%d Pokemon) ---\n", s->nb);
    if (s->nb == 0) {
        printf("Le PC est vide.\n");
    }
    for (i = 0; i < s->nb; i++) {
        printf("%d. %s (Niv.%d) - PV: %d/%d\n", i + 1, s->pokemons[i].nom,
               s->pokemons[i].niveau, s->pokemons[i].pv_actuel, s->pokemons[i].pv_max);
    }
}

void stockage_liberer(Stockage* s) {
    free(s->pokemons);
    s->pokemons = NULL;
    s->nb = 0;
    s->capacite = 0;
}

int stockage_deposer(Pokemon equipe[], int* nb_equipe, Stockage* s, int index) {
    int i;

    if (index < 0 || index >= *nb_equipe) {
        printf("Numero invalide.\n");
        return 0;
    }
    if (*nb_equipe == 1) {
        printf("Vous devez garder au moins un Pokemon dans votre equipe !\n");
        return 0;
    }
    if (!stockage_ajouter(s, equipe[index])) {
        return 0;
    }

    printf("%s a ete depose dans le PC.\n", equipe[index].nom);

    for (i = index; i < *nb_equipe - 1; i++) {
        equipe[i] = equipe[i + 1];
    }
    (*nb_equipe)--;
    return 1;
}

int stockage_reprendre(Pokemon equipe[], int* nb_equipe, Stockage* s, int index) {
    if (*nb_equipe >= EQUIPE_MAX) {
        printf("Votre equipe est pleine (%d/%d) !\n", *nb_equipe, EQUIPE_MAX);
        return 0;
    }
    if (!stockage_retirer(s, index, &equipe[*nb_equipe])) {
        printf("Numero invalide.\n");
        return 0;
    }

    printf("%s rejoint votre equipe !\n", equipe[*nb_equipe].nom);
    (*nb_equipe)++;
    return 1;
}

void stockage_menu(Pokemon equipe[], int* nb_equipe, Stockage* s) {
    int choix = -1;
    int numero;
    int i;

    while (choix != 0) {
        printf("\n===== PC de stockage =====\n");
        printf("1. Voir le PC\n");
        printf("2. Deposer un Pokemon de l'equipe\n");
        printf("3. Reprendre un Pokemon du PC\n");
        printf("0. Quitter le PC\n");
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n') {}
            choix = -1;
            continue;
        }

        if (choix == 1) {
            stockage_afficher(s);
        } else if (choix == 2) {
            printf("\n--- Votre equipe ---\n");
            for (i = 0; i < *nb_equipe; i++) {
                printf("%d. %s (Niv.%d)\n", i + 1, equipe[i].nom, equipe[i].niveau);
            }
            printf("Numero du Pokemon a deposer : ");
            if (scanf("%d", &numero) != 1) {
                while (getchar() != '\n') {}
                continue;
            }
            stockage_deposer(equipe, nb_equipe, s, numero - 1);
        } else if (choix == 3) {
            stockage_afficher(s);
            printf("Numero du Pokemon a reprendre : ");
            if (scanf("%d", &numero) != 1) {
                while (getchar() != '\n') {}
                continue;
            }
            stockage_reprendre(equipe, nb_equipe, s, numero - 1);
        } else if (choix != 0) {
            printf("Choix invalide.\n");
        }
    }
}
