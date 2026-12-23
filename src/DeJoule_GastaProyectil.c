#include "variables.h"

/* 0x8006C960: busca en las 64 primeras entradas de g_efectos una en la casilla (x, y) ocupada y con
 * lanzador == NUMERO_KAIN. Si la encuentra, la libera (EFECTO_LIBRE) y devuelve 1; si no, 0. */
int DeJoule_GastaProyectil(int x, int y)
{
    Efecto *p;
    int i;

    p = g_efectos;
    for (i = 0; i < 64; i++) {
        if (p->px >> 21 == x && p->py >> 21 == y && p->estado != EFECTO_LIBRE && p->lanzador == NUMERO_KAIN) {
            p->estado = EFECTO_LIBRE;
            return 1;
        }
        p++;
    }
    return 0;
}
