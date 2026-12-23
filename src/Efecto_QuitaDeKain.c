#include "variables.h"

/* 0x8004D978: en las 64 primeras entradas de g_efectos, pone EFECTO_LIBRE en las que tienen
 * lanzador == NUMERO_KAIN. */
void Efecto_QuitaDeKain(void)
{
    Efecto *p;
    int i;

    p = g_efectos;
    for (i = 0; i < 64; i++) {
        if (p->lanzador == NUMERO_KAIN) {
            p->estado = EFECTO_LIBRE;
        }
        p++;
    }
}
