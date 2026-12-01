#include <capacite.h>
#include <pokemon.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

Capacite capacite_creer(const char* nom,const char* description,CategorieCapacite categorie, int puissance, int precision, int pp_max){
    Capacite c;
    strncpy(c.nom,nom,31);
    c.nom[31] = '\0';
    strncpy(c.description,description,199);
    c.description[199] = '\0';
    c.categorie=categorie;
    c.puissance=puissance;
    c.precision=precision;
    c.pp_max=pp_max;
    c.pp_actuel=pp_max;
    return c;
}

void capacite_utiliser(Capacite* c, Pokemon* lanceur, Pokemon* cible){
    printf("%s utilises %s !\n",lanceur->nom,c->nom );

    int p=lanceur->precision-cible->esquive;
    if(p>6){
        p=6;
    }
    if(p<-6){
        p=-6;
    }

    int chance_touche = c->precision;

    if(p<0){
        chance_touche = (c->precision * 3) / (3 - p);
    }else if(p>0){
        chance_touche = (c->precision * (3 + p)) / 3;
    }
    if ((rand()%100) + 1 > chance_touche){
        printf("Mais l'attaque echoue !\n");
        return;
    }

    int pv_perdu = 0;
    int cm = (rand()%16) + 85;

    if (c->categorie == PHYSIQUE){
        int degats_base = (((2 * lanceur->niveau / 5 + 2) * lanceur->attaque * c->puissance) / cible->defense) / 50 + 2;
        pv_perdu=degats_base*cm;
    }else if (c->categorie == SPECIALE){
        int degats_base = (((2 * lanceur->niveau / 5 + 2) * lanceur->attaque_speciale * c->puissance) / cible->defense_speciale) / 50 + 2;
        pv_perdu=degats_base*cm;
    }
    cible->pv_actuel-=pv_perdu;

    printf("Touché ! %s perd %d points de vie !",c->nom,pv_perdu);
}