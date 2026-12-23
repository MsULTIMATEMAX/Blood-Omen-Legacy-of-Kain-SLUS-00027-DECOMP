#include "variables.h"

/* 0x8004BAD8: como Poligono_AgrandaFT4 pero con un POLY_GT4: agranda el
 * poligono p alrededor de su centro: mueve cada esquina pct * ancho / 400 en x
 * y pct * alto / 400 en y. */
void Poligono_AgrandaGT4(POLY_GT4 *p, int pct)
{
    int dx;
    int dy;

    dx = (pct * (p->x1 - p->x0)) / 100 >> 2;
    dy = (pct * (p->y2 - p->y1)) / 100 >> 2;
    p->x0 -= dx;
    p->x1 += dx;
    p->x2 -= dx;
    p->x3 += dx;
    p->y0 -= dy;
    p->y1 -= dy;
    p->y2 += dy;
    p->y3 += dy;
}
