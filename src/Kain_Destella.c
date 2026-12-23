#include "funciones.h"

/* Pone los cuatro colores del POLY_GT4 de Kain a c. */
#define COLOR_KAIN(c) \
    g_kain->prim.r0 = c; g_kain->prim.g0 = c; g_kain->prim.b0 = c; \
    g_kain->prim.r1 = c; g_kain->prim.g1 = c; g_kain->prim.b1 = c; \
    g_kain->prim.r2 = c; g_kain->prim.g2 = c; g_kain->prim.b2 = c; \
    g_kain->prim.r3 = c; g_kain->prim.g3 = c; g_kain->prim.b3 = c

/* 0x8002BD9C: un paso del destello de Kain (g_destello baja de 0x60 a 0): su brillo sube y baja dos
 * veces; en la segunda mitad de cada destello usa la pagina g_paginas_4bits[1] (paleta 0x3470) o
 * g_paginas_4bits[0] (0x3430). Sube su ficha (Sprite_SubeCuadro) y lo dibuja. En 0x31 llama a
 * Kain_PoneAlAzar (o pone TELEPORT_VIAJA si no era TELEPORT_NO); al acabar borra teleport y copia
 * g_rastro_guardadas en g_rastro_copias. */
void Kain_Destella(void)
{
    int c;

    if (g_destello > 0x30) {
        if (g_destello > 0x50) {
            c = (0x60 - g_destello) * 8 + 0x87;
        } else {
            c = 0xF8 - (0x50 - g_destello) * 8;
            g_kain->prim.tpage = g_paginas_4bits[1];
            g_kain->prim.clut = 0x3470;
        }
    } else {
        if (g_destello > 0x10) {
            c = (0x30 - g_destello) * 8 + 7;
        } else {
            c = 0xF8 - (0x10 - g_destello) * 8;
            g_kain->prim.tpage = g_paginas_4bits[0];
            g_kain->prim.clut = 0x3430;
        }
    }
    COLOR_KAIN(c);
    Sprite_SubeCuadro(g_kain->pixeles, g_kain->fichas + g_kain->cuadro, 0, g_kain_bits == 8);
    DrawPrim(&g_kain->prim);
    if (g_destello == 0x31) {
        if (g_kain->teleport == TELEPORT_NO) {
            Kain_PoneAlAzar();
        } else {
            g_kain->teleport = TELEPORT_VIAJA;
        }
    }
    g_destello--;
    if (g_destello == 0) {
        g_kain->teleport = TELEPORT_NO;
        g_rastro_copias = g_rastro_guardadas;
    }
}
