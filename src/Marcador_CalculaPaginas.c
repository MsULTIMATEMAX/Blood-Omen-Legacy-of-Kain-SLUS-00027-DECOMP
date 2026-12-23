#include "variables.h"

/* 0x80039D38: calcula 6 paginas de textura en g_marcador_paginas con GetTPage (modo,
 * x e y de tres tablas locales en .rodata) y prepara con las tres primeras los
 * DR_MODE que empiezan en g_marcador_modos. */
void Marcador_CalculaPaginas(void)
{
    long colores[6] = { COLORES_16BITS, COLORES_8BITS, COLORES_8BITS, COLORES_16BITS, COLORES_8BITS, COLORES_16BITS };
    long x[6] = { 0x280, 0x340, 0x2C0, 0x280, 0x280, 0xC0 };
    long y[6] = { 0, 0, 0, 0, 0, 0 };
    int i;

    for (i = 0; i < 6; i++) {
        g_marcador_paginas[i] = GetTPage(colores[i], MEZCLA_MITAD, x[i], y[i]);
    }
    for (i = 0; i < 3; i++) {
        SetDrawMode(&g_marcador_modos[i], 0, 0, g_marcador_paginas[i], 0);
    }
}
