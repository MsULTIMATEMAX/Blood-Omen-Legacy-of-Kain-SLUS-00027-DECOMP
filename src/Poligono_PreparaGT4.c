#include "variables.h"

/* 0x8004B148: prepara un POLY_GT4 (SetPolyGT4, SetShadeTex, SetSemiTrans) con
 * la pagina de textura tpage, pone a 0 algunas coordenadas de textura (u0, v0,
 * v1 y u2) y sus cuatro colores a 0x80. */
void Poligono_PreparaGT4(POLY_GT4 *p, unsigned short tpage, int shade, int semi)
{
    SetPolyGT4(p);
    SetShadeTex(p, shade);
    SetSemiTrans(p, semi);
    p->tpage = tpage;
    p->u0 = 0;
    p->v0 = 0;
    p->v1 = 0;
    p->u2 = 0;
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
