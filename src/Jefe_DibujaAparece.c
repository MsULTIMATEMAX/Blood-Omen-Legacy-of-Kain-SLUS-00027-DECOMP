#include "variables.h"

/* 0x8005EE98: como Jefe_DibujaDesvanece, con n + 49: dibuja p con un gris que sube y
 * baja; en el punto mas alto le pone la pagina de textura g_pagina_objetos (si flag)
 * o g_pagina_jefe y la paleta 0x34F0. */
void Jefe_DibujaAparece(POLY_FT4 *p, int n, int flag)
{
    int c;

    n += 49;
    if (n < 33) {
        c = n * 8 - 1;
    } else {
        c = 0xF8 - (n - 33) * 8;
    }
    if (n == 33) {
        if (flag) {
            p->tpage = g_pagina_objetos;
        } else {
            p->tpage = g_pagina_jefe;
        }
        p->clut = 0x34F0;
    }
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    DrawPrim(p);
}
