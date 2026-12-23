#include "funciones.h"

/* 0x80042DF4: prepara dos POLY_FT4 (g_poli_rayo y g_poli_enerbank) con sus paletas y
 * paginas de textura. */
void Hechizo_PreparaPoligonos(void)
{
    g_poli_rayo.tpage = g_inv_paginas[9];
    g_poli_rayo.clut = 0x3730;
    Poligono_IniciaFT4(&g_poli_rayo, 1, 1);
    g_poli_enerbank.tpage = GetTPage(COLORES_8BITS, MEZCLA_SUMA, 0x300, 0);
    g_poli_enerbank.clut = 0x3770;
    Poligono_IniciaFT4(&g_poli_enerbank, 1, 0);
}
