#include "variables.h"

/* 0x8004D7B4: dice si Kain tiene el arma o la armadura v. */
unsigned char Inventario_TieneEquipo(int v)
{
    unsigned char found;
    int i;

    found = 0;
    for (i = 0; i < g_inventario.num_equipo; i++) {
        if (g_inventario.equipo[i] == v) {
            found = 1;
            break;
        }
    }
    return found;
}
