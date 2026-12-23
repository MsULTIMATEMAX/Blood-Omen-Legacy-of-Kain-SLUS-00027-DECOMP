#include "variables.h"

/* 0x8004D814: recorre g_mapa.zonas hasta la entrada con x a 0 y marca con CASILLA_ZONA en el mapa
 * el rectangulo de las que tienen paso == 1 y no estan en ZONA_ABIERTA. El contador del original
 * nunca avanza (solo para en x == 0). */
void Zona_MarcaTodas(void)
{
    Zona *e;
    int i;
    int r;
    int c;
    unsigned char *row;

    for (e = g_mapa.zonas, i = 0; i < 255; e++) {
        if (e->x == 0) {
            return;
        }
        if (e->paso == 1 && e->estado != ZONA_ABIERTA) {
            for (r = 0; r < e->alto; r++) {
                for (c = 0; c < e->ancho; c++) {
                    row = g_mapa.tipos[e->fila + r];
                    row[e->col + c] = CASILLA_ZONA;
                }
            }
        }
    }
}
