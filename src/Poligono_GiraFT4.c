#include "variables.h"

/* 0x80035DA8: gira el POLY_FT4 p (un rectangulo) g grados alrededor de su
 * centro (cx, cy). Calcula las esquinas 0 y 1; la 3 y la 2 son sus opuestas. */
void Poligono_GiraFT4(POLY_FT4 *p, int g)
{
    int cx;
    int cy;
    int dx;
    int dy;
    int a;
    int c;
    int s;
    int t;
    int u;
    int e;
    int w;
    int h;

    w = (p->x1 - p->x0) >> 1;
    h = (p->y2 - p->y1) >> 1;
    cx = p->x0 + w;
    cy = p->y0 + h;
    dx = p->x0 - cx;
    dy = p->y0 - cy;
    a = (g << 12) / 360;
    c = rcos(a);
    s = rsin(a);
    t = (dx * c - dy * s) >> 12;
    p->x0 = t + cx;
    p->x3 = cx - t;
    u = (dx * s + dy * c) >> 12;
    p->y0 = u + cy;
    p->y3 = cy - u;
    e = -dx;
    t = (e * c - dy * s) >> 12;
    p->x1 = t + cx;
    p->x2 = cx - t;
    u = (e * s + dy * c) >> 12;
    p->y1 = u + cy;
    p->y2 = cy - u;
}
