#include "combat.h"
#include "pokemon.h"
#include "capacite.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    Pokemon salameche;
    Pokemon bulbizarre;
    Capacite flammeche;
    Capacite rugissement;

    srand((unsigned int)time(NULL));

    salameche = pokemon_creer("Salameche", TYPE_FEU, 50, 15, 18, 10, 12, 16);
    bulbizarre = pokemon_creer("Bulbizarre", TYPE_PLANTE, 55, 12, 15, 14, 14, 11);

    flammeche = capacite_creer("Flammeche", "Envoie une petite flamme sur l'ennemi.",
                               TYPE_FEU, SPECIALE, EFFET_AUCUN, 40, 100, 25);
    rugissement = capacite_creer("Rugissement", "Baisse la defense de la cible.",
                                 TYPE_NORMAL, STATUT, EFFET_BAISSE_DEFENSE, 0, 100, 40);

    pokemon_apprendre_capacite(&salameche, flammeche);
    pokemon_apprendre_capacite(&salameche, rugissement);

    capacite_afficher(&salameche.capacites[0]);
    capacite_utiliser(&salameche.capacites[1], &salameche, &bulbizarre);
    capacite_utiliser(&salameche.capacites[0], &salameche, &bulbizarre);

    return 0;
}
