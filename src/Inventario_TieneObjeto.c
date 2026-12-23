#include "variables.h"

/* 0x8004D754: dice si Kain lleva el objeto v. */
unsigned char Inventario_TieneObjeto(int v)
{
    unsigned char found;
    int i;

    found = 0;
    for (i = 0; i < g_inventario.num_objetos; i++) {
        if (g_inventario.objetos[i] == v) {
            found = 1;
            break;
        }
    }
    return found;
}
