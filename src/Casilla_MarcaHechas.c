#include "variables.h"

/* 0x8004C11C: en las 255 ESPECIAL_VOZ o ESPECIAL_IMAGEN del mapa cuyo bit ya esta puesto en la
 * tabla de bits g_casillas_hechas, pone hecho = 1. */
void Casilla_MarcaHechas(void)
{
    CasillaEspecial *e;
    int i;

    e = g_mapa.especiales;
    for (i = 0; i < 255; i++) {
        if ((e->tipo == ESPECIAL_VOZ || e->tipo == ESPECIAL_IMAGEN)
            && ((g_casillas_hechas[e->bit >> 3] >> (e->bit & 7)) & 1)) {
            e->hecho = 1;
        }
        e++;
    }
}
