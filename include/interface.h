#ifndef DEF_HEADER_INTERFACE
#define DEF_HEADER_INTERFACE

#include "pokemon.h"
#include "carte.h"
#include "stockage.h"

typedef struct {
    char nom[32];
    Pokemon equipe[EQUIPE_MAX];
    int nb_pokemon;
    int pos_x;
    int pos_y;
    Stockage pc;
} Dresseur;

void interface_afficher_titre(void);
void interface_afficher_carte_jeu(const Carte* c, const Dresseur* d);
void interface_afficher_pokemon(const Pokemon* p);
void interface_soigner_equipe(Dresseur* d);
void interface_combat_sauvage(Dresseur* d);
void interface_boucle_jeu(Dresseur* d, Carte* c);
void interface_menu_principal(void);

#endif
