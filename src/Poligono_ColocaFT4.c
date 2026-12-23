#include "variables.h"

/* 0x8004BD98: coloca el POLY_FT4 p en pantalla: la posicion (x, y) del mundo
 * (16.16) se escala por g_escala menos el origen (g_vista_px, g_vista_py).
 * Sin el flag la x queda centrada (menos w / 2). Rectangulo de w x h. */
void Poligono_ColocaFT4(POLY_FT4 *p, long x, long y, int w, int h, int flag)
{
    int sx, sy;

    sx = (((x >> 16) * g_escala) >> 12) - ((g_vista_px * g_escala) >> 12);
    sy = (((y >> 16) * g_escala) >> 12) - ((g_vista_py * g_escala) >> 12);
    if (flag == 0) {
        p->x0 = sx - (w >> 1);
    } else {
        p->x0 = sx;
    }
    p->y0 = sy;
    p->x1 = p->x0 + w;
    p->y1 = p->y0;
    p->x2 = p->x0;
    p->y2 = p->y0 + h;
    p->x3 = p->x0 + w;
    p->y3 = p->y0 + h;
}
