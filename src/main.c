#include "carte.h"
#include <stdio.h>

int main(void) {
    Carte route1 = carte_creer("Route_01", 12, 24);
    carte_remplir_zone(&route1, 3, 2, 8, 5, CASE_HERBE);
    carte_placer_element(&route1, 18, 3, CASE_SOIN);
    carte_editeur_interactif(&route1);
    return 0;
}