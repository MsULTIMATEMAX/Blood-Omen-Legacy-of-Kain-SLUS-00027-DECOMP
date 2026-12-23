#include "variables.h"

/* 0x8005EF24: dibuja p con un gris que depende de n (sube hasta n = 32 y luego
 * baja); con n == 32 le pone antes la pagina de textura g_pagina_objetos_suma (si flag) o
 * g_pagina_jefe_suma. */
void Jefe_DibujaDesvanece(POLY_FT4 *p, int n, int flag)
{
    int c;

    if (n > 32) {
        c = (49 - n) * 8 + 0x7F;
    } else {
        c = n * 8 - 1;
    }
    if (n == 32) {
        if (flag) {
            p->tpage = g_pagina_objetos_suma;
        } else {
            p->tpage = g_pagina_jefe_suma;
        }
        p->clut = 0x3E70;
    }
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    DrawPrim(p);
}
