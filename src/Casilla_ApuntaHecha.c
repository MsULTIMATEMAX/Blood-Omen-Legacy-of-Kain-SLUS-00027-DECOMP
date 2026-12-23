#include "variables.h"

/* 0x8004C0E0: apunta que Kain ya paso por la casilla especial e: pone a 1 su bit
 * de la tabla de bits g_casillas_hechas y e->hecho. */
void Casilla_ApuntaHecha(CasillaEspecial *e)
{
    unsigned int n;

    n = e->bit;
    g_casillas_hechas[n >> 3] |= 1 << (n & 7);
    e->hecho = 1;
}
