#include "interface.h"
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL));
    interface_menu_principal();
    return 0;
}