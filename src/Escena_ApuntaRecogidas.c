#include "variables.h"

/* 0x80022054: anade a la lista g_escena_libre (id ELEMENTO_RECOGIDA + i,
 * 0, x e y en pixeles) las entradas usadas de g_mapa.recogidas con salto y sin oculta
 * que estan en la zona visible alrededor de (g_vista_x, g_vista_y).
 * Devuelve cuantas anadio. */
int Escena_ApuntaRecogidas(void)
{
    Recogida *e;
    int n;
    int i;
    int xmax;
    int xmin;
    int ymax;
    int ymin;
    short oy;

    n = 0;
    xmax = g_vista_x + g_casillas_vista + 3;
    xmin = g_vista_x - 3;
    ymax = g_vista_y + g_casillas_vista;
    ymin = g_vista_y - 3;
    oy = g_vista_py - 16;
    for (i = 0, e = g_mapa.recogidas; i < 50; i++, e++) {
        if (e->estado == RECOGIDA_HECHA || e->salto == 0 || e->oculta != 0) {
            continue;
        }
        if (xmin < e->x && e->x < xmax && ymin < e->y && e->y < ymax) {
            g_escena_libre->id = i + ELEMENTO_RECOGIDA;
            g_escena_libre->banderas = 0;
            g_escena_libre->y = e->y * 32 - oy;
            n++;
            g_escena_libre->x = e->x * 32;
            g_escena_libre++;
        }
    }
    return n;
}
