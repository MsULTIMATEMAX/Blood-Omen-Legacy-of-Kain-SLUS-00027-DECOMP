#include "variables.h"

/* 0x80021EDC: como Escena_ApuntaRecogidas pero con las entradas de g_mapa.zonas (hasta la primera
 * con x = 0): anade las que tienen paso y estan en la zona visible (id ELEMENTO_ZONA + i). La y se
 * corrige con la ficha g_mapa.hojas[f][c] del dibujo actual (f y c salen de su valor); las de
 * ZONA_ABIERTA van con y = 0. */
int Escena_ApuntaZonas(void)
{
    Zona *e;
    int n;
    int i;
    short v;
    int h;
    int f;
    int c;
    int xmax;
    int xmin;
    int ymax;
    int ymin;
    short oy;

    n = 0;
    xmax = (g_vista_x + g_casillas_vista + 3) * 32;
    xmin = (g_vista_x - 5) * 32;
    ymax = (g_vista_y + g_casillas_vista + 3) * 32;
    ymin = (g_vista_y - 5) * 32;
    oy = g_vista_py + 0x18;
    for (e = g_mapa.zonas, i = 0; i < 255; e++, i++) {
        if (e->x == 0) {
            break;
        }
        if (e->paso == 0) {
            continue;
        }
        if (xmin < e->x && e->x < xmax && ymin < e->y && e->y < ymax) {
            v = g_mapa.zonas[i].valor[g_mapa.zonas[i].estado];
            f = v >> 6;
            c = v;
            c &= 0x1F;
            h = g_mapa.hojas[f][c].h;
            g_escena_libre->id = i + ELEMENTO_ZONA;
            g_escena_libre->banderas = 0;
            if (e->estado == ZONA_ABIERTA) {
                g_escena_libre->y = 0;
            } else {
                g_escena_libre->y = e->y + h - oy;
            }
            n++;
            g_escena_libre->x = e->x;
            g_escena_libre++;
        }
    }
    return n;
}
