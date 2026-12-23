#include "variables.h"

/* 0x800309FC: deja en ruta[2].x hacia donde tiene que ir el objeto: dentro de su zona
 * (entre ruta[0] y ruta[1]), al contrario de donde mira; fuera, hacia ruta[3]. */
void Objeto_VuelveASuZona(Objeto *o)
{
    int d;
    int dx;
    int dy;
    unsigned char r;

    r = o->dir;
    if (o->x >= o->ruta[0].x && o->x <= o->ruta[1].x && o->y >= o->ruta[0].y && o->y <= o->ruta[1].y) {
        r = (r + 4) & 7;
    } else {
        d = 0;
        dx = o->ruta[3].x - (o->px >> 21);
        dy = o->ruta[3].y - (o->py >> 21);
        if (dx < 0) {
            d = LADO_IZQUIERDA;
        } else if (dx > 0) {
            d = LADO_DERECHA;
        }
        if (dy < 0) {
            d += LADO_ARRIBA;
        } else if (dy > 0) {
            d += LADO_ABAJO;
        }
        r = g_direccion_signos[d];
    }
    o->ruta[2].x = r;
}
