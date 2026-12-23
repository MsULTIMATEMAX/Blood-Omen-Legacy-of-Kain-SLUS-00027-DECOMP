#include "funciones.h"

/* 0x8003B76C: dibuja el sprite g_sprite_barra de 13x1 en (0xF8, 0xE4 -
 * g_barra_vida_hecha), con u = 0 si g_vida_sube (o en 0xE3 y u = 14 si no); la
 * v baja con g_barra_vida_hecha. Despues pone g_vida_max_lineas = 0 y llama a
 * Marcador_PintaVidaMax. */
void Marcador_PintaVida(void)
{
    if (g_vida_sube != 0) {
        g_sprite_barra.x0 = 0xF8;
        g_sprite_barra.w = 0xD;
        g_sprite_barra.h = 1;
        g_sprite_barra.u0 = 0;
        g_sprite_barra.y0 = 0xE4 - g_barra_vida_hecha;
        g_sprite_barra.v0 = 0xA0 - g_barra_vida_hecha;
    } else {
        g_sprite_barra.x0 = 0xF8;
        g_sprite_barra.u0 = 0xE;
        g_sprite_barra.w = 0xD;
        g_sprite_barra.h = 1;
        g_sprite_barra.y0 = 0xE3 - g_barra_vida_hecha;
        g_sprite_barra.v0 = 0x9F - g_barra_vida_hecha;
    }
    DrawPrim(&g_sprite_barra);
    g_vida_max_lineas = 0;
    Marcador_PintaVidaMax();
}
