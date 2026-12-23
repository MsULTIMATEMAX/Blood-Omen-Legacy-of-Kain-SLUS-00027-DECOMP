#include "variables.h"

/* 0x8004BC9C: coloca el poligono p del cuadro f en (x, y) con la escala
 * g_escala respecto al punto (g_vista_px, g_vista_py) y pone las esquinas de
 * su textura. */
void Poligono_ColocaCuadroGT4(POLY_GT4 *p, long x, long y, FichaCuadro *f)
{
    long s = g_escala;
    long ox;
    long oy;
    int u;
    int v;
    int w;
    int h;

    oy = g_vista_py;
    y = (y >> 16) + f->y + g_sprite_dy;
    x = (x >> 16) + f->x;
    ox = g_vista_px;
    p->x0 = ((x * s) >> 12) - ((ox * s) >> 12);
    p->y0 = ((y * s) >> 12) - ((oy * s) >> 12);
    v = f->alto;
    u = f->ancho;
    w = (u * s) >> 12;
    p->x1 = p->x0 + w;
    p->y1 = p->y0;
    h = v * s;
    p->x3 = p->x0 + w;
    p->u1 = u;
    h = h >> 12;
    p->v2 = v;
    p->u3 = u;
    p->v3 = v;
    p->y2 = p->y0 + h;
    p->x2 = p->x0;
    p->y3 = p->y0 + h;
}
