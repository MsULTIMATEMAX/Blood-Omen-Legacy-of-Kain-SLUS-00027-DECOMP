#include "variables.h"

/* 0x8003BA84: dibuja dos indicadores del marcador con g_sprite_barra: uno de 28 x
 * 29 segun g_hora y otro de 14 x 14 segun g_dia_luna y g_tramo_dia. */
void Marcador_DibujaReloj(void)
{
    signed char b;
    signed char r;
    int k;
    long e;

    b = g_hora >> 2;
    e = g_dia_luna;
    g_sprite_barra.w = 0x1C;
    g_sprite_barra.h = 0x1D;
    g_sprite_barra.x0 = 0x10B;
    g_sprite_barra.y0 = 0xC7;
    g_sprite_barra.u0 = (b % 3) * 28 + 0x2A;
    r = b % 12;
    g_sprite_barra.v0 = (r / 3) * 29;
    DrawPrim(&g_marcador_modos[2]);
    k = e & 7;
    DrawPrim(&g_sprite_barra);
    g_sprite_barra.w = 0xE;
    g_sprite_barra.h = 0xE;
    if (g_tramo_dia == TRAMO_NOCHE) {
        g_sprite_barra.u0 = (e & 3) * 14 + 0x2A;
        g_sprite_barra.v0 = (k >> 2) * 14 - 0x6C;
    } else {
        g_sprite_barra.u0 = 0x4A;
        g_sprite_barra.v0 = 0x74;
    }
    g_sprite_barra.x0 = 0x112;
    g_sprite_barra.y0 = 0xB7;
    DrawPrim(&g_sprite_barra);
    g_marcador_reloj = 0;
}
