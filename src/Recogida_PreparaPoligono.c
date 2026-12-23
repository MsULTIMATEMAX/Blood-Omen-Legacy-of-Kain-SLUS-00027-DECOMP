#include "variables.h"

/* 0x80024F04: prepara un POLY_FT4 semitransparente (paleta 0x34F0, pagina
 * g_pagina_objetos, gris 0x80) y un POLY_F4 semitransparente azul oscuro (10, 20,
 * 40). */
void Recogida_PreparaPoligono(POLY_FT4 *ft4, POLY_F4 *f4)
{
    ft4->clut = 0x34F0;
    ft4->tpage = g_pagina_objetos;
    SetPolyFT4(ft4);
    SetSemiTrans(ft4, 1);
    SetShadeTex(ft4, 0);
    ft4->r0 = 0x80;
    ft4->g0 = 0x80;
    ft4->b0 = 0x80;
    SetPolyF4(f4);
    SetSemiTrans(f4, 1);
    f4->r0 = 10;
    f4->g0 = 20;
    f4->b0 = 40;
}
