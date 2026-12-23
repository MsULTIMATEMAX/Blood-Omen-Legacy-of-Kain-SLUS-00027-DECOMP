#include "variables.h"

/* 0x80021A68: dibuja prim sombreado con el gris v en sus cuatro esquinas y
 * deja sus colores en 0x80. */
void Poligono_DibujaGrisGT4(POLY_GT4 *p, int v)
{
    SetShadeTex(p, 0);
    p->r0 = v;
    p->g0 = v;
    p->b0 = v;
    p->r1 = v;
    p->g1 = v;
    p->b1 = v;
    p->r2 = v;
    p->g2 = v;
    p->b2 = v;
    p->r3 = v;
    p->g3 = v;
    p->b3 = v;
    DrawPrim(p);
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->r1 = 0x80;
    p->g1 = 0x80;
    p->b1 = 0x80;
    p->r2 = 0x80;
    p->g2 = 0x80;
    p->b2 = 0x80;
    p->r3 = 0x80;
    p->g3 = 0x80;
    p->b3 = 0x80;
}
