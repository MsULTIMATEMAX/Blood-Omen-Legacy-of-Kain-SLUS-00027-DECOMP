#include "variables.h"

/* 0x8003BA0C: dibuja g_sprite_barra de 13 x 13 en (0xF8, 0xD9 - g_barra_vida_max_hecha). */
void Marcador_DibujaTapa(void)
{
    g_sprite_barra.w = 0xD;
    g_sprite_barra.h = 0xD;
    g_sprite_barra.u0 = 0x1C;
    g_sprite_barra.v0 = 0x8A;
    g_sprite_barra.x0 = 0xF8;
    g_sprite_barra.y0 = 0xD9 - g_barra_vida_max_hecha;
    DrawPrim(&g_sprite_barra);
}
