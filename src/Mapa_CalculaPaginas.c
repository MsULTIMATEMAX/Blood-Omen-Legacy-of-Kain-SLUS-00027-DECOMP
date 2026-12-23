#include "variables.h"

/* 0x800176C8: calcula 8 paginas de textura de 8 bits a partir de sus tablas
 * de semitransparencia, x e y. */
void Mapa_CalculaPaginas(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_huecos_pagina[i] = GetTPage(COLORES_8BITS, g_huecos_modo[i], g_huecos_x[i], g_huecos_y[i]);
    }
}
