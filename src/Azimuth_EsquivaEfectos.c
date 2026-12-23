#include "variables.h"

/* 0x8006A4C8: si alguna entrada ocupada de g_efectos que no ha lanzado Azimuth (el primer objeto de
 * g_mapa.objetos) esta a 4 casillas o menos de ella en x e y, la pone en OBJETO_ATACA2
 * (ANIM_ATACA2), que es su salto (Azimuth_DibujaSalto). */
void Azimuth_EsquivaEfectos(void)
{
    Objeto *o;
    Efecto *e;
    int i;
    int x;
    int y;

    o = g_mapa.objetos;
    for (i = 0, e = g_efectos; i < 64; i++, e++) {
        if (e->estado == EFECTO_LIBRE) {
            continue;
        }
        if (e->lanzador == o->numero) {
            continue;
        }
        x = e->px >> 21;
        y = e->py >> 21;
        if (x >= o->x - 4 && x <= o->x + 4 && y >= o->y - 4 && y <= o->y + 4) {
            o->estado = OBJETO_ATACA2;
            o->anim = ANIM_ATACA2;
        }
    }
}
