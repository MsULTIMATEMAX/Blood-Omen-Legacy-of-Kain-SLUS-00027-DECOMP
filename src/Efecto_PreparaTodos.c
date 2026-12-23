#include "funciones.h"

/* 0x8004D8F8: prepara las 64 primeras entradas de g_efectos: libres (EFECTO_LIBRE), con su poligono
 * (Poligono_IniciaFT4) y la pagina de textura g_pagina_efectos. */
void Efecto_PreparaTodos(void)
{
    Efecto *p;
    int i;

    p = g_efectos;
    for (i = 0; i < 64; i++) {
        p->estado = EFECTO_LIBRE;
        Poligono_IniciaFT4(&p->prim, 1, 1);
        p->prim.tpage = g_pagina_efectos;
        p++;
    }
}
