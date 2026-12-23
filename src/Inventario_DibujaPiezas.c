#include "variables.h"

/* 0x8001ED10: dibuja las primeras g_piezas (modulo 9) piezas del sprite
 * g_sprite_pieza: una cuadricula de 3 x 3 en la textura (u 0/0x18/0x30, v 0/0x14/
 * 0x28) colocadas en x 0 y en y de 0xCA hacia arriba (tablas locales en
 * .rodata). */
void Inventario_DibujaPiezas(void)
{
    long y[9] = { 0xCA, 0xB3, 0x9C, 0x85, 0x6E, 0x57, 0x40, 0x29, 0x12 };
    long u[9] = { 0, 0x18, 0x30, 0, 0x18, 0x30, 0, 0x18, 0x30 };
    long v[9] = { 0, 0, 0, 0x14, 0x14, 0x14, 0x28, 0x28, 0x28 };
    int i;

    g_piezas %= 9;
    for (i = 0; i < g_piezas; i++) {
        g_sprite_pieza.u0 = u[i];
        g_sprite_pieza.v0 = v[i];
        g_sprite_pieza.x0 = 0;
        g_sprite_pieza.y0 = y[i];
        DrawPrim(&g_sprite_pieza);
    }
}
