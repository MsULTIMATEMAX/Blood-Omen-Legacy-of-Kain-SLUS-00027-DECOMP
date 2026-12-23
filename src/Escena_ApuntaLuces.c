#include "variables.h"

/* 0x80022398: como Escena_ApuntaRecogidas pero con las entradas de g_mapa.luces (hasta
 * la primera libre): anade a la lista g_escena_libre (ELEMENTO_LUZ + i, 1, x e y en
 * pixeles) las que estan en la zona visible, salvo las de de_noche cuando
 * g_tramo_dia vale 2. Devuelve cuantas anadio. */
int Escena_ApuntaLuces(void)
{
    Luz *e;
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
    ymax = g_vista_y + g_casillas_vista + 3;
    ymin = g_vista_y - 3;
    oy = g_vista_py - 31;
    for (e = g_mapa.luces, i = 0; i < 64; e++, i++) {
        if (e->clase < 0) {
            break;
        }
        if (xmin < e->x && e->x < xmax && ymin < e->y && e->y < ymax &&
            (e->de_noche == 0 || g_tramo_dia != TRAMO_DIA)) {
            g_escena_libre->id = i + ELEMENTO_LUZ;
            g_escena_libre->banderas = ESCENA_SE_VE;
            g_escena_libre->y = e->y * 32 - oy;
            n++;
            g_escena_libre->x = e->x * 32;
            g_escena_libre++;
        }
    }
    return n;
}
