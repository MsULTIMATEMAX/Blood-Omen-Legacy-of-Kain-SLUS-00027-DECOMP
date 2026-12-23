#include "variables.h"

/* 0x80022160: como Escena_ApuntaRecogidas pero con los 64 efectos de g_efectos: anade a la lista
 * g_escena_libre (ELEMENTO_EFECTO + i, 0, x, y). Los que lanzan Nupraptor, Moebius y DeJoule (o los
 * de PROYECTIL_GAS) van fijos abajo (x 0xFF); PROYECTIL_MANCHA y PROYECTIL_BARRIDO, en (0, 0); los
 * demas, si estan en la zona visible, en su x y en su y mas el alto de su cuadro
 * (g_proyectil22_desde o g_proyectil_desde). Devuelve cuantos anadio. */
int Escena_ApuntaEfectos(void)
{
    Efecto *e;
    int n;
    int i;
    int xmax;
    int xmin;
    int ymax;
    int ymin;
    short abajo;

    n = 0;
    xmax = (g_vista_x + g_casillas_vista + 3) << 21;
    xmin = (g_vista_x - 3) << 21;
    ymax = (g_vista_y + g_casillas_vista + 3) << 21;
    ymin = (g_vista_y - 3) << 21;
    abajo = (g_casillas_vista << 5) - 0x21;
    for (i = 0, e = g_efectos; i < 64; e++, i++) {
        if ((e->tipo_lanzador == PERSONAJE_NUPRAPTOR || e->tipo_lanzador == PERSONAJE_MOEBIUS
             || e->tipo_lanzador == PERSONAJE_DEJOULE || e->tipo == PROYECTIL_GAS)
            && e->estado != EFECTO_LIBRE) {
            n++;
            g_escena_libre->id = i + ELEMENTO_EFECTO;
            g_escena_libre->banderas = 0;
            g_escena_libre->y = abajo;
            g_escena_libre->x = 0xFF;
            g_escena_libre++;
        } else if ((e->tipo == PROYECTIL_MANCHA || e->tipo == PROYECTIL_BARRIDO) && e->estado != EFECTO_LIBRE) {
            n++;
            g_escena_libre->id = i + ELEMENTO_EFECTO;
            g_escena_libre->banderas = 0;
            g_escena_libre->y = 0;
            g_escena_libre->x = 0;
            g_escena_libre++;
        } else if (xmin < e->px && e->px < xmax && ymin < e->py && e->py < ymax && e->estado != EFECTO_LIBRE) {
            g_escena_libre->id = i + ELEMENTO_EFECTO;
            g_escena_libre->banderas = 0;
            if (e->tipo == 0xFF) {
                g_escena_libre->y = (e->py >> 16) - g_vista_py - 1;
            } else if (e->tipo == PROYECTIL_PUA) {
                g_escena_libre->y = ((g_proyectil22_desde[e->dir_anim][4][1] + e->py) >> 16) - g_vista_py + 1;
            } else {
                g_escena_libre->y = ((g_proyectil_desde[e->tipo][e->dir_anim][1] + e->py) >> 16) - g_vista_py + 1;
            }
            n++;
            g_escena_libre->x = e->px >> 16;
            g_escena_libre++;
        }
    }
    return n;
}
