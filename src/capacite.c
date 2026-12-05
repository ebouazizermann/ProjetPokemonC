#include "capacite.h"
#include "pokemon.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

const char* type_vers_chaine(TypeElement type) {
    if (type == TYPE_FEU) return "Feu";
    if (type == TYPE_EAU) return "Eau";
    if (type == TYPE_PLANTE) return "Plante";
    if (type == TYPE_ELECTRIK) return "Electrik";
    return "Normal";
}

Capacite capacite_creer(const char* nom, const char* description, TypeElement type,
                        CategorieCapacite categorie, EffetStatut effet,
                        int puissance, int precision, int pp_max) {
    Capacite c;
    strncpy(c.nom, nom, 31);
    c.nom[31] = '\0';
    strncpy(c.description, description, 199);
    c.description[199] = '\0';
    c.type = type;
    c.categorie = categorie;
    c.effet = effet;
    c.puissance = puissance;
    c.precision = precision;
    c.pp_max = pp_max;
    c.pp_actuel = pp_max;
    return c;
}

double capacite_calculer_efficacite(TypeElement type_attaque, TypeElement type_defenseur) {
    if (type_attaque == TYPE_FEU) {
        if (type_defenseur == TYPE_PLANTE) return 2.0;
        if (type_defenseur == TYPE_EAU || type_defenseur == TYPE_FEU) return 0.5;
    } else if (type_attaque == TYPE_EAU) {
        if (type_defenseur == TYPE_FEU) return 2.0;
        if (type_defenseur == TYPE_PLANTE || type_defenseur == TYPE_EAU) return 0.5;
    } else if (type_attaque == TYPE_PLANTE) {
        if (type_defenseur == TYPE_EAU) return 2.0;
        if (type_defenseur == TYPE_FEU || type_defenseur == TYPE_PLANTE) return 0.5;
    } else if (type_attaque == TYPE_ELECTRIK) {
        if (type_defenseur == TYPE_EAU) return 2.0;
        if (type_defenseur == TYPE_PLANTE || type_defenseur == TYPE_ELECTRIK) return 0.5;
    }
    return 1.0;
}

static void appliquer_effet_statut(const Capacite* c, Pokemon* lanceur, Pokemon* cible) {
    int soin;
    if (c->effet == EFFET_SOIN) {
        soin = (lanceur->pv_max * c->puissance) / 100;
        if (soin < 1) soin = 1;
        lanceur->pv_actuel += soin;
        if (lanceur->pv_actuel > lanceur->pv_max) {
            lanceur->pv_actuel = lanceur->pv_max;
        }
        printf("%s recupere %d PV !\n", lanceur->nom, soin);
    } else if (c->effet == EFFET_BOOST_ATTAQUE) {
        if (lanceur->cran_attaque < 6) {
            lanceur->cran_attaque += 1;
            printf("L'attaque de %s augmente !\n", lanceur->nom);
        } else {
            printf("L'attaque de %s ne peut plus augmenter !\n", lanceur->nom);
        }
    } else if (c->effet == EFFET_BAISSE_DEFENSE) {
        if (cible->cran_defense > -6) {
            cible->cran_defense -= 1;
            printf("La defense de %s baisse !\n", cible->nom);
        } else {
            printf("La defense de %s ne peut plus baisser !\n", cible->nom);
        }
    } else if (c->effet == EFFET_BAISSE_PRECISION) {
        if (cible->precision > -6) {
            cible->precision -= 1;
            printf("La precision de %s baisse !\n", cible->nom);
        } else {
            printf("La precision de %s ne peut plus baisser !\n", cible->nom);
        }
    }
}

void capacite_utiliser(Capacite* c, Pokemon* lanceur, Pokemon* cible) {
    int p;
    int chance_touche;
    int pv_perdu;
    int cm;
    int degats_base;
    double efficacite;
    int atk;
    int def;

    if (c == NULL || lanceur == NULL || cible == NULL) {
        return;
    }

    if (c->pp_actuel <= 0) {
        printf("%s n'a plus de PP pour utiliser %s !\n", lanceur->nom, c->nom);
        return;
    }

    c->pp_actuel--;
    printf("%s utilise %s ! (PP restants : %d/%d)\n", lanceur->nom, c->nom, c->pp_actuel, c->pp_max);

    p = lanceur->precision - cible->esquive;
    if (p > 6) p = 6;
    if (p < -6) p = -6;

    chance_touche = c->precision;
    if (p < 0) {
        chance_touche = (c->precision * 3) / (3 - p);
    } else if (p > 0) {
        chance_touche = (c->precision * (3 + p)) / 3;
    }

    if ((rand() % 100) + 1 > chance_touche) {
        printf("Mais l'attaque echoue !\n");
        return;
    }

    if (c->categorie == STATUT) {
        appliquer_effet_statut(c, lanceur, cible);
        return;
    }

    cm = (rand() % 16) + 85;
    efficacite = capacite_calculer_efficacite(c->type, cible->type);

    if (efficacite > 1.5) {
        printf("C'est super efficace !\n");
    } else if (efficacite < 0.8) {
        printf("Ce n'est pas tres efficace...\n");
    }

    if (c->categorie == PHYSIQUE) {
        atk = pokemon_stat_effective(lanceur->attaque, lanceur->cran_attaque);
        def = pokemon_stat_effective(cible->defense, cible->cran_defense);
        degats_base = (((2 * lanceur->niveau / 5 + 2) * atk * c->puissance) / def) / 50 + 2;
    } else {
        degats_base = (((2 * lanceur->niveau / 5 + 2) * lanceur->attaque_speciale * c->puissance) / cible->defense_speciale) / 50 + 2;
    }

    pv_perdu = (int)((degats_base * cm * efficacite) / 100.0);
    pokemon_subir_degats(cible, pv_perdu);

    printf("Touché ! %s perd %d points de vie ! (PV restants : %d/%d)\n",
           cible->nom, pv_perdu, cible->pv_actuel, cible->pv_max);
}

void capacite_afficher(const Capacite* c) {
    if (c == NULL) return;
    printf("- %s [%s] | Puissance: %d | Precision: %d%% | PP: %d/%d\n  Description: %s\n",
           c->nom, type_vers_chaine(c->type), c->puissance,
           c->precision, c->pp_actuel, c->pp_max, c->description);
}

void capacite_restaurer_pp(Capacite* c) {
    if (c != NULL) {
        c->pp_actuel = c->pp_max;
    }
}