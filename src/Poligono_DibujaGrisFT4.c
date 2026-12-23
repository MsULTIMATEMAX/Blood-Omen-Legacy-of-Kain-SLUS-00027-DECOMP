#include "variables.h"

/* 0x80021A00: dibuja prim sombreado con el gris v (r = g = b = v) y despues lo
 * deja como estaba (0x80, sin sombreado). */
void Poligono_DibujaGrisFT4(POLY_FT4 *prim, unsigned char v)
{
    SetShadeTex(prim, 0);
    prim->r0 = v;
    prim->g0 = v;
    prim->b0 = v;
    DrawPrim(prim);
    prim->r0 = 0x80;
    prim->g0 = 0x80;
    prim->b0 = 0x80;
    SetShadeTex(prim, 1);
}
