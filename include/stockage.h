#ifndef DEF_HEADER_STOCKAGE
#define DEF_HEADER_STOCKAGE

#include "pokemon.h"

#define EQUIPE_MAX 8

typedef struct {
    Pokemon* pokemons;
    int nb;
    int capacite;
} Stockage;

void stockage_init(Stockage* s);

int stockage_ajouter(Stockage* s, Pokemon p);

int stockage_retirer(Stockage* s, int index, Pokemon* sortie);

void stockage_afficher(const Stockage* s);

void stockage_liberer(Stockage* s);

int stockage_deposer(Pokemon equipe[], int* nb_equipe, Stockage* s, int index);

int stockage_reprendre(Pokemon equipe[], int* nb_equipe, Stockage* s, int index);

void stockage_menu(Pokemon equipe[], int* nb_equipe, Stockage* s);

#endif
